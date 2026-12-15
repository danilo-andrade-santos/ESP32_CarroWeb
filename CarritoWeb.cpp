#include "CarritoWeb.h"
#include "PaginaWeb.h"

void CarritoWeb::iniciar(const char* ssid, const char* senha, bool modoAP, bool usarTarefa) {
  _modoAP = modoAP;

  if (modoAP) {
    WiFi.mode(WIFI_AP);
    WiFi.softAP(ssid, senha);
  } else {
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, senha);  // nao trava esperando conectar
  }

  _servidor.on("/", HTTP_GET, [this]() { _servidor.send_P(200, "text/html", PAGINA_HTML); });
  _servidor.on("/e", HTTP_GET, [this]() { evento(); });      // cliques
  _servidor.on("/s", HTTP_GET, [this]() { responder(); });   // estado atual
  _servidor.onNotFound([this]() { _servidor.send(404, "text/plain", "404"); });
  _servidor.begin();
  _iniciado = true;

  if (usarTarefa) {
    _tarefaAtiva = true;
    xTaskCreate(tarefa, "carritoWeb", 4096, this, 1, NULL);
  }
}

void CarritoWeb::tarefa(void* p) {
  CarritoWeb* web = static_cast<CarritoWeb*>(p);
  for (;;) {
    web->processar();
    delay(2);
  }
}

void CarritoWeb::atualizar() {
  if (!_tarefaAtiva) processar();
}

void CarritoWeb::processar() {
  _servidor.handleClient();

  // Sem sinal por muito tempo com direcao ativa: para o carrinho
  bool andando = frente || tras || esquerda || direita;
  if (andando && (millis() - _ultimoMov > timeoutMovimento)) soltar();

  // Mesma seguranca para a buzina: sem sinal, desliga
  if (buzina && (millis() - _ultimoBuz > timeoutMovimento)) buzina = false;
}

bool CarritoWeb::estaOperante() {
  return _iniciado && (_modoAP || WiFi.status() == WL_CONNECTED);
}

bool CarritoWeb::temCliente() {
  return _ultimoContato != 0 && (millis() - _ultimoContato < 3000);
}

IPAddress CarritoWeb::ip() {
  return _modoAP ? WiFi.softAPIP() : WiFi.localIP();
}

// Chega como /e?s=<sessao>&i=<id>&k=<tecla>
// O site reenvia o mesmo id ate receber a resposta. Se o id ja foi aplicado,
// so confirma de novo, sem repetir a acao (um clique nunca vale por dois).
void CarritoWeb::evento() {
  uint32_t s = _servidor.arg("s").toInt();
  uint32_t i = _servidor.arg("i").toInt();
  String k = _servidor.arg("k");
  int v = _servidor.arg("v").toInt();

  if (s != _sessao) {  // pagina nova (recarregada): reinicia a contagem
    _sessao = s;
    _ultimoId = 0;
  }
  if (i > _ultimoId) {
    _ultimoId = i;
    aplicar(k, v);
  }
  responder();
}

void CarritoWeb::aplicar(const String& k, int v) {
  if (k == "mus") {
    musica = !musica;
  } else if (k == "rai") {
    rainbow = !rainbow;
  } else if (k == "bz") {
    buzina = (v != 0);
    _ultimoBuz = millis();
  } else if (k == "far") {
    farol = !farol;
  } else if (k == "vel") {
    velocidadeAtiva = !velocidadeAtiva;
  } else if (k == "sl") {
    velocidade = constrain(v, 0, 150);  // mesmo limite do slider do site
  } else if (k == "F" || k == "B" || k == "L" || k == "R" || k == "S") {
    frente   = (k == "F");
    tras     = (k == "B");
    esquerda = (k == "L");
    direita  = (k == "R");
    _ultimoMov = millis();
  }
}

void CarritoWeb::soltar() {
  frente = false;
  tras = false;
  esquerda = false;
  direita = false;
}

void CarritoWeb::responder() {
  _ultimoContato = millis();
  String j = String("{\"mus\":") + (musica ? 1 : 0) + ",\"rai\":" + (rainbow ? 1 : 0) +
             ",\"far\":" + (farol ? 1 : 0) + ",\"vel\":" + (velocidadeAtiva ? 1 : 0) +
             ",\"sl\":" + (int)velocidade + "}";
  _servidor.sendHeader("Cache-Control", "no-store");
  _servidor.send(200, "application/json", j);
}
