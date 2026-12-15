#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

// Biblioteca do site do Carrito Dioguitos.
// Cuida do Wi-Fi, do servidor, da pagina e dos cliques. O programa principal
// so le as variaveis publicas abaixo.
//
// Uso:
//   CarritoWeb web;
//   setup(): web.iniciar();
//   loop():  if (web.frente) { ... }   // web.atualizar() e opcional

class CarritoWeb {
public:
  // ===== Direcao: true enquanto o botao esta pressionado =====
  volatile bool frente   = false;
  volatile bool tras     = false;
  volatile bool esquerda = false;
  volatile bool direita  = false;

  // ===== Buzina: true enquanto o botao esta pressionado =====
  volatile bool buzina = false;

  // ===== Liga/desliga: o site envia so o clique, a biblioteca inverte o valor =====
  volatile bool musica  = false;
  volatile bool rainbow = false;
  volatile bool farol   = false;

  // ===== Velocidade: interruptor + slider do site (0 a 150) =====
  volatile bool velocidadeAtiva = false;  // true = usar o slider como velocidade
  volatile int  velocidade      = 0;      // valor do slider (0 a 150)

  // Seguranca: se a direcao ficar sem sinal por este tempo (ms), o carrinho para
  uint32_t timeoutMovimento = 1000;

  CarritoWeb(uint16_t porta = 80) : _servidor(porta) {}

  // TODO: trocar a senha padrao do Wi-Fi (minimo de 8 caracteres)
  // modoAP = true  -> a ESP32 cria a rede (acesse http://192.168.4.1)
  // modoAP = false -> a ESP32 entra na rede informada (use ip() para ver o endereco)
  // usarTarefa = true -> o servidor roda sozinho em segundo plano
  void iniciar(const char* ssid = "Carrito Dioguitos", const char* senha = "12345678",
               bool modoAP = true, bool usarTarefa = true);

  void atualizar();       // so faz algo se usarTarefa = false
  bool estaOperante();    // servidor ligado e Wi-Fi ok
  bool temCliente();      // o site falou com a ESP32 nos ultimos 3 s
  IPAddress ip();

private:
  WebServer _servidor;
  bool _modoAP = true, _iniciado = false, _tarefaAtiva = false;
  uint32_t _sessao = 0, _ultimoId = 0, _ultimoMov = 0, _ultimoContato = 0, _ultimoBuz = 0;

  void processar();
  void evento();
  void responder();
  void aplicar(const String& k, int v);
  void soltar();
  static void tarefa(void* p);
};
