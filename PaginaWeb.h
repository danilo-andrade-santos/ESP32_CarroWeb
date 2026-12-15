#pragma once
#include <Arduino.h>

// GERADO AUTOMATICAMENTE por tools/gerar_PaginaWeb.py a partir da pasta site/.
// Nao edite este arquivo a mao: mexa no site/ e rode o gerador de novo.
const char PAGINA_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="pt-br">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<title>Carrito Dioguitos</title>
<style>
:root{--bg:#050b1f;--a:#3b82f6;--b:#22d3ee}*{box-sizing:border-box;-webkit-tap-highlight-color:transparent;user-select:none;-webkit-user-select:none}body{margin:0;min-height:100dvh;display:flex;flex-direction:column;align-items:center;justify-content:center;gap:22px;padding:20px 16px;background:radial-gradient(circle at 50% -10%,#1d3a8a,var(--bg) 62%);color:#e6efff;font:600 16px system-ui,sans-serif}h1{margin:0;font-size:1.4rem;letter-spacing:.5px;text-align:center;background:linear-gradient(90deg,var(--b),var(--a));-webkit-background-clip:text;background-clip:text;color:transparent}.st{font-size:.75rem;opacity:.7;display:flex;align-items:center;gap:6px;justify-content:center;margin-top:4px}.st i{width:8px;height:8px;border-radius:50%;background:#64748b;transition:.3s}.st i.on{background:#22c55e;box-shadow:0 0 8px #22c55e}.card{width:min(92vw,380px);padding:18px;border-radius:24px;background:rgba(20,40,100,.35);border:1px solid rgba(96,165,250,.25);backdrop-filter:blur(8px);box-shadow:0 10px 40px rgba(0,20,80,.5)}.pad{display:grid;grid-template:repeat(3,1fr) / repeat(3,1fr);gap:10px;aspect-ratio:1;margin:auto;width:100%;max-width:300px}.pad button{font-size:clamp(1.6rem,8vw,2.2rem)}.pad .c{grid-area:2 / 2;border-radius:50%;font-size:clamp(1.3rem,7vw,1.8rem);background:linear-gradient(145deg,#0ea5e9,#1d4ed8)}button{border:0;color:#fff;cursor:pointer;border-radius:20px;background:linear-gradient(145deg,#2563eb,#1e40af);box-shadow:0 6px 16px rgba(37,99,235,.4),inset 0 1px 0 rgba(255,255,255,.25);transition:transform .08s,box-shadow .15s,filter .15s;touch-action:none}button:active,button.p{transform:scale(.93);filter:brightness(1.3);box-shadow:0 0 24px var(--b),inset 0 1px 0 rgba(255,255,255,.3)}.row{display:grid;grid-template-columns:1fr 1fr;gap:12px}.t{flex:1;display:flex;align-items:center;justify-content:space-between;padding:14px 16px;font-size:.95rem;touch-action:manipulation;background:rgba(30,64,175,.35);box-shadow:none;border:1px solid rgba(96,165,250,.3)}.t b{width:42px;height:24px;border-radius:12px;background:#334155;position:relative;transition:.25s}.t b:after{content:"";position:absolute;top:3px;left:3px;width:18px;height:18px;border-radius:50%;background:#fff;transition:.25s}.t.on{border-color:var(--b)}.t.on b{background:linear-gradient(90deg,var(--a),var(--b))}.t.on b:after{left:21px}.t:active{transform:scale(.97)}.vl{grid-column:1 / -1;padding:4px 4px 0;transition:.25s}.vl.off{opacity:.4}.vl label{display:flex;justify-content:space-between;font-size:.9rem;margin-bottom:6px}.vl input{width:100%;height:28px;accent-color:var(--b)}@media (max-width:340px){.row{grid-template-columns:1fr}}
</style>
</head>
<body>
<div>
<h1>🚗 Carrito Dioguitos</h1>
<div class="st"><i id="s"></i><span id="sl">sem conexão</span></div>
</div>
<div class="card">
<div class="pad">
<button data-d="F" style="grid-area:1/2">▲</button>
<button data-d="L" style="grid-area:2/1">⟲</button>
<button class="c" id="hn" aria-label="Buzina">📣</button>
<button data-d="R" style="grid-area:2/3">⟳</button>
<button data-d="B" style="grid-area:3/2">▼</button>
</div>
</div>
<div class="card row">
<button class="t" data-k="mus">🎵 Música<b></b></button>
<button class="t" data-k="rai">🌈 Rainbow<b></b></button>
<button class="t" data-k="far">💡 Farol<b></b></button>
<button class="t" data-k="vel">⚡ Velocidade<b></b></button>
<div class="vl off" id="sc">
<label><span>Nível</span><output id="sv">0</output></label>
<input type="range" id="sr" min="0" max="150" value="0" disabled>
</div>
</div>
<script>
const $ = s => document.querySelector(s);
const S = Math.floor(Math.random() * 1e9);   // número da sessão (muda a cada vez que a página abre)
let id = 0;       // contador dos eventos
let q = [];       // fila de eventos esperando para serem enviados
let busy = 0;     // 1 enquanto um evento está sendo enviado
let cur = "";     // direção que está pressionada agora ("" = nenhuma)
let ka;           // timer que repete a direção enquanto o botão está pressionado
let drag = 0;     // 1 enquanto o dedo está arrastando o slider
function con(v) {
$("#s").className = v ? "on" : "";
$("#sl").textContent = v ? "conectado" : "reconectando…";
}
function pvel(on, v) {
const r = $("#sr");
r.disabled = !on;
$("#sc").classList.toggle("off", !on);
if (!drag) {
r.value = v;
$("#sv").textContent = v;
}
}
function st(o) {
for (const k of ["mus", "rai", "far", "vel"]) {
$(`[data-k=${k}]`).classList.toggle("on", !!o[k]);
}
pvel(o.vel, o.sl);
}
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
function ev(k) {
const l = q[q.length - 1];
if (l && l.k === k && k.length == 1) return;
q.push({ i: ++id, k });
pump();
}
function mv(d, el) {
if (d === cur) return;
cur = d;
clearInterval(ka);
ev(d || "S");
if (d) ka = setInterval(() => ev(d), 300);
document.querySelectorAll(".pad button[data-d]").forEach(b => b.classList.toggle("p", b === el));
}
document.querySelectorAll(".pad button[data-d]").forEach(b => {
b.onpointerdown = e => {
e.preventDefault();
b.setPointerCapture(e.pointerId);
mv(b.dataset.d, b);
};
b.onpointerup = b.onpointercancel = () => mv("");
b.oncontextmenu = e => e.preventDefault();
});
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
const K = { ArrowUp: "F", w: "F", ArrowDown: "B", s: "B", ArrowLeft: "L", a: "L", ArrowRight: "R", d: "R" };
addEventListener("keydown", e => {
const d = K[e.key];
if (d) mv(d, $(`[data-d=${d}]`));
});
addEventListener("keyup", e => {
if (K[e.key]) mv("");
});
addEventListener("blur", () => {
mv("");
hup();
});
document.querySelectorAll(".t").forEach(b => b.onclick = () => {
const on = b.classList.toggle("on");
ev(b.dataset.k);
if (b.dataset.k === "vel") pvel(on, $("#sr").value);
});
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
setInterval(() => {
if (!busy && !q.length) {
fetch("/s", { cache: "no-store" })
.then(r => r.json())
.then(o => { con(1); st(o); })
.catch(() => con(0));
}
}, 2000);
</script>
</body>
</html>
)rawliteral";
