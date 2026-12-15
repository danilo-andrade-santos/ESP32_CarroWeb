// ===== Carrito Dioguitos - lógica do site =====
//
// Como funciona:
//   1. Cada clique vira um "evento" com um número (id) e entra numa fila.
//   2. A fila manda um evento por vez para a ESP32:  /e?s=<sessao>&i=<id>&k=<comando>&v=<valor>
//   3. O evento só sai da fila quando a ESP32 responde. Se a rede falhar, ele é reenviado.
//   4. A ESP32 guarda o último id aplicado, então um clique reenviado nunca vale por dois.
//
// Comandos (k):  F B L R S = direções e parar | bz = buzina | mus rai far vel = liga/desliga | sl = slider

// ----- Atalhos e variáveis -----
const $ = s => document.querySelector(s);
const S = Math.floor(Math.random() * 1e9);   // número da sessão (muda a cada vez que a página abre)
let id = 0;       // contador dos eventos
let q = [];       // fila de eventos esperando para serem enviados
let busy = 0;     // 1 enquanto um evento está sendo enviado
let cur = "";     // direção que está pressionada agora ("" = nenhuma)
let ka;           // timer que repete a direção enquanto o botão está pressionado
let drag = 0;     // 1 enquanto o dedo está arrastando o slider

// ----- Atualização da tela -----

// Bolinha e texto de conexão
function con(v) {
  $("#s").className = v ? "on" : "";
  $("#sl").textContent = v ? "conectado" : "reconectando…";
}

// Liga/desliga o slider de velocidade e mostra o valor (sem mexer nele enquanto é arrastado)
function pvel(on, v) {
  const r = $("#sr");
  r.disabled = !on;
  $("#sc").classList.toggle("off", !on);
  if (!drag) {
    r.value = v;
    $("#sv").textContent = v;
  }
}

// Atualiza os interruptores com o estado real que a ESP32 devolveu
function st(o) {
  for (const k of ["mus", "rai", "far", "vel"]) {
    $(`[data-k=${k}]`).classList.toggle("on", !!o[k]);
  }
  pvel(o.vel, o.sl);
}

// ----- Fila de envio -----

// Envia o primeiro evento da fila e espera a resposta da ESP32
function pump() {
  if (busy || !q.length) return;
  busy = 1;
  const e = q[0];
  fetch(`/e?s=${S}&i=${e.i}&k=${e.k}&v=${e.v ?? 0}`, { cache: "no-store" })
    .then(r => r.json())
    .then(o => {
      q.shift();          // confirmado: sai da fila
      busy = 0;
      con(1);
      if (!q.length) st(o);
      pump();             // manda o próximo, se tiver
    })
    .catch(() => {
      busy = 0;           // falhou: o evento continua na fila e tenta de novo
      con(0);
      setTimeout(pump, 300);
    });
}

// Coloca um evento na fila (ignora direção repetida em sequência)
function ev(k) {
  const l = q[q.length - 1];
  if (l && l.k === k && k.length == 1) return;
  q.push({ i: ++id, k });
  pump();
}

// ----- Direções -----

// Muda a direção atual. "" = soltou o botão = manda S (parar).
// Enquanto segura, repete a direção a cada 300 ms (a ESP32 para sozinha se o sinal sumir).
function mv(d, el) {
  if (d === cur) return;
  cur = d;
  clearInterval(ka);
  ev(d || "S");
  if (d) ka = setInterval(() => ev(d), 300);
  document.querySelectorAll(".pad button[data-d]").forEach(b => b.classList.toggle("p", b === el));
}

// Botões de direção: apertou = anda, soltou = para
document.querySelectorAll(".pad button[data-d]").forEach(b => {
  b.onpointerdown = e => {
    e.preventDefault();
    b.setPointerCapture(e.pointerId);
    mv(b.dataset.d, b);
  };
  b.onpointerup = b.onpointercancel = () => mv("");
  b.oncontextmenu = e => e.preventDefault();
});

// ----- Buzina -----
// Segurar = buzina ligada (reenvia enquanto segura). Soltar = desliga.
const H = $("#hn");
let hk = 0;   // timer que repete o sinal da buzina

function hv(v) {
  const l = q[q.length - 1];
  if (l && l.k === "bz" && l.v === v) return;
  q.push({ i: ++id, k: "bz", v });
  pump();
}

function hup() {
  if (!hk) return;
  clearInterval(hk);
  hk = 0;
  H.classList.remove("p");
  hv(0);
}

H.onpointerdown = e => {
  e.preventDefault();
  H.setPointerCapture(e.pointerId);
  H.classList.add("p");
  hv(1);
  hk = setInterval(() => hv(1), 300);
};
H.onpointerup = H.onpointercancel = hup;
H.oncontextmenu = e => e.preventDefault();

// ----- Teclado (para testar no computador): setas ou W A S D -----
const K = { ArrowUp: "F", w: "F", ArrowDown: "B", s: "B", ArrowLeft: "L", a: "L", ArrowRight: "R", d: "R" };

addEventListener("keydown", e => {
  const d = K[e.key];
  if (d) mv(d, $(`[data-d=${d}]`));
});
addEventListener("keyup", e => {
  if (K[e.key]) mv("");
});
// Se a aba perder o foco, solta tudo por segurança
addEventListener("blur", () => {
  mv("");
  hup();
});

// ----- Interruptores (música, rainbow, farol, velocidade) -----
// O site só manda o clique; quem inverte o valor (liga <-> desliga) é a ESP32.
document.querySelectorAll(".t").forEach(b => b.onclick = () => {
  const on = b.classList.toggle("on");
  ev(b.dataset.k);
  if (b.dataset.k === "vel") pvel(on, $("#sr").value);
});

// ----- Slider de velocidade -----
// Só o último valor importa, então ele substitui um valor antigo que ainda esteja na fila.
function sendV(v) {
  for (let j = q.length - 1; j >= (busy ? 1 : 0); j--) {
    if (q[j].k === "sl") q.splice(j, 1);
  }
  q.push({ i: ++id, k: "sl", v });
  pump();
}

const R = $("#sr");
R.oninput = () => {
  drag = 1;
  $("#sv").textContent = R.value;
  sendV(+R.value);
};
R.onchange = R.onpointerup = () => { drag = 0; };

// ----- Consulta o estado a cada 2 s (mantém a tela igual à ESP32 e mostra se a conexão caiu) -----
setInterval(() => {
  if (!busy && !q.length) {
    fetch("/s", { cache: "no-store" })
      .then(r => r.json())
      .then(o => { con(1); st(o); })
      .catch(() => con(0));
  }
}, 2000);
