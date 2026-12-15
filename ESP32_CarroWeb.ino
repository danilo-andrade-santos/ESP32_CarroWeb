#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_NeoPixel.h>
#include "BuzzerPassivo.h"
#include <Adafruit_NeoPixel.h>
#include "FitaLed.h"
#include "CarritoWeb.h"

// ===== Ponte H 1 =====
const int P1_ENA = 32;
const int P1_IN1 = 33;
const int P1_IN2 = 25;
const int P1_IN3 = 26;
const int P1_IN4 = 14;
const int P1_ENB = 27;

// ===== Ponte H 2 =====
const int P2_ENA = 23;
const int P2_IN1 = 19;
const int P2_IN2 = 18;
const int P2_IN3 = 17;  // TX2
const int P2_IN4 = 16;  // RX2
const int P2_ENB = 4;

const int PWM_MAX = 150;

// ===== Periféricos =====
const int PINO_SDA    = 21;
const int PINO_SCL    = 22;
const int PINO_POT    = 34;
const int PINO_BUZZER = 13;  // ativo em LOW
const int PINO_LED    = 5;

ModoBuzzer acaoBuzzer = BUZZER_DESLIGADO;

const int NUM_LEDS = 4;  // ajuste para a sua fita

bool Rainbow = false;

LiquidCrystal_I2C lcd(0x27, 16, 2);  // se não aparecer, teste 0x3F
BuzzerPassivo buzzer(PINO_BUZZER);   // pino do buzzer
FitaLed leds(NUM_LEDS, PINO_LED);
CarritoWeb web;

    // for (int i = 0; i <= 2; i++) {
    //   meusSensores[LED_REDE_ELETRICA].cor[i] = Verde_Vermelho[escalaLeds][i];
    // }

enum LedsTorno {
  Tras01, //
  Tras02, //
  Frente01, //
  Frente02, //       
};

SensorLed meusLeds[4] = { // struct que a biblioteca da fita led recebe como informação
  //{        Led,          {R,    G,    B},    piscando}
  {      Tras01,            {255,   0,   0},    false}, // --
  {      Tras02,            {255,   0,   0},    false}, // --
  {      Frente01,          {0,   0,   0},    false}, // --
  {      Frente02,          {0,   0,   0},    false}, // --
};

void setup() {

  Wire.begin(PINO_SDA, PINO_SCL);
  buzzer.iniciar();

  lcd.init();
  lcd.backlight();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Porche Dioguitos");
  lcd.setCursor(0, 1);
  lcd.print("------2077------");

  pinMode(P1_ENA, OUTPUT);
  pinMode(P1_IN1, OUTPUT);
  pinMode(P1_IN2, OUTPUT);
  pinMode(P1_IN3, OUTPUT);
  pinMode(P1_IN4, OUTPUT);
  pinMode(P1_ENB, OUTPUT);
  pinMode(P2_ENA, OUTPUT);
  pinMode(P2_IN1, OUTPUT);
  pinMode(P2_IN2, OUTPUT);
  pinMode(P2_IN3, OUTPUT);
  pinMode(P2_IN4, OUTPUT);
  pinMode(P2_ENB, OUTPUT);

  analogWrite(P1_ENA, 0);
  digitalWrite(P1_IN1, LOW);
  digitalWrite(P1_IN2, LOW);
  digitalWrite(P1_IN3, LOW);
  digitalWrite(P1_IN4, LOW);
  analogWrite(P1_ENB, 0);
  analogWrite(P2_ENA, 0);
  digitalWrite(P2_IN1, LOW);
  digitalWrite(P2_IN2, LOW);
  digitalWrite(P2_IN3, LOW);
  digitalWrite(P2_IN4, LOW);
  analogWrite(P2_ENB, 0);

  pinMode(PINO_POT, INPUT);
  
  web.iniciar();               // rede "Carrito Dioguitos", senha 12345678

}

void loop() {

  // lembre-se de brincar com o LCD viu ---------------------------------------------

  // mapear a velocidade para os motores usando o potenciometro e escrever essas velocidades nos pinos ENA e ENB
    // integrar o slider do site em uma relação de if e else com o botão de acionamento do slider

  int vel;
  if (web.velocidadeAtiva) {
    vel = web.velocidade;
  } else {
    int poten = analogRead(PINO_POT);
    vel = map(poten, 0, 4095, 0, PWM_MAX);
  }

  analogWrite(P1_ENA, vel);
  analogWrite(P1_ENB, vel);
  analogWrite(P2_ENA, vel);
  analogWrite(P2_ENB, vel);

  // mapear a velocidade para os motores usando o potenciometro e escrever essas velocidades nos pinos ENA e ENB

  // coletar valor de rainbow do site e atribuir a variavel dos leds

  Rainbow = web.rainbow;

  // coletar valor de rainbow do site e atribuir a variavel dos leds

  // coletar variavel do farol no site, e ligar ou desligar o farol,

  if(web.farol) {

    meusLeds[Frente01].cor[0] = 255;
    meusLeds[Frente01].cor[1] = 255;
    meusLeds[Frente01].cor[2] = 255;

    meusLeds[Frente02].cor[0] = 255;
    meusLeds[Frente02].cor[1] = 255;
    meusLeds[Frente02].cor[2] = 255;

    meusLeds[Tras01].cor[0] = 255;
    meusLeds[Tras01].cor[1] = 0;
    meusLeds[Tras01].cor[2] = 0;

    meusLeds[Tras02].cor[0] = 255;
    meusLeds[Tras02].cor[1] = 0;
    meusLeds[Tras02].cor[2] = 0;

  } else {

    meusLeds[Frente01].cor[0] = 0;
    meusLeds[Frente01].cor[1] = 0;
    meusLeds[Frente01].cor[2] = 0;

    meusLeds[Frente02].cor[0] = 0;
    meusLeds[Frente02].cor[1] = 0;
    meusLeds[Frente02].cor[2] = 0;

    meusLeds[Tras01].cor[0] = 0;
    meusLeds[Tras01].cor[1] = 0;
    meusLeds[Tras01].cor[2] = 0;

    meusLeds[Tras02].cor[0] = 0;
    meusLeds[Tras02].cor[1] = 0;
    meusLeds[Tras02].cor[2] = 0;
    
  }
   
  // coletar variavel do farol no site, e ligar ou desligar o farol, 

  // lógica de if e else if, e else verificando os botões do site se algum deles estiver pressionado fazer a ação equivalente // para isso primeiro criar funções

  if(web.frente) {

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("  calma ai  ");
    lcd.setCursor(0, 1);
    lcd.print("esse e o meu max");

    frente();

    meusLeds[Tras01].piscando = false;
    meusLeds[Tras02].piscando = false;

    acaoBuzzer = BUZZER_DESLIGADO;
  } else if(web.tras) {

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("  sai de ");
    lcd.setCursor(0, 1);
    lcd.print("tras merdinha");
    tras();

    meusLeds[Tras01].piscando = true;
    meusLeds[Tras02].piscando = true;

    acaoBuzzer = BUZZER_BIPE;
  } else if(web.esquerda) {

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("  esquerdaaaaa  ");
    esquerda();

    meusLeds[Tras01].piscando = false;
    meusLeds[Tras02].piscando = false;

    acaoBuzzer = BUZZER_DESLIGADO;
  } else if(web.direita) {

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("  dirreitaaaaa  ");
    direita();

    meusLeds[Tras01].piscando = false;
    meusLeds[Tras02].piscando = false;

    acaoBuzzer = BUZZER_DESLIGADO;
  } else {
    parar();

    meusLeds[Tras01].piscando = false;
    meusLeds[Tras02].piscando = false;

    acaoBuzzer = BUZZER_DESLIGADO;
  }

    // aqui dentro também  deve haver a mudança dos leds, e o controle do buzzer, junto com a utilização das funções para mover o carrinho
  // lógica de if e else if, e else verificando os botões do site se algum deles estiver pressionado fazer a ação equivalente

  // coletar o valor de musica do site e inserir isso na lógica padrão do buzzer com bip bip // integrar isso só apos a primeira lógica para sobreescrever ela

  if (web.musica) {
    acaoBuzzer = BUZZER_MARIO;
  }
 
  if (web.buzina) {

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(" anda logo ");
    lcd.setCursor(0, 1);
    lcd.print("cocozinho");

    acaoBuzzer = BUZZER_CONTINUO; 
  }

  // desenvolver lógica de buzina com bip continuo

  buzzer.atualizar(acaoBuzzer);
  leds.atualizar(Rainbow, meusLeds);

}

  // função 1, virar a direita

void esquerda() {
  digitalWrite(P1_IN1, HIGH);
  digitalWrite(P1_IN2, LOW);

  digitalWrite(P1_IN3, LOW);
  digitalWrite(P1_IN4, HIGH);

  digitalWrite(P2_IN1, LOW);
  digitalWrite(P2_IN2, HIGH);

  digitalWrite(P2_IN3, HIGH);
  digitalWrite(P2_IN4, LOW);
}

  // função 1, virar a direita
  // função 2, virar a esquerda

void direita() {
  digitalWrite(P1_IN1, LOW);
  digitalWrite(P1_IN2, HIGH);

  digitalWrite(P1_IN3, HIGH);
  digitalWrite(P1_IN4, LOW);

  digitalWrite(P2_IN1, HIGH);
  digitalWrite(P2_IN2, LOW);

  digitalWrite(P2_IN3, LOW);
  digitalWrite(P2_IN4, HIGH);
}

  // função 2, virar a esquerda
  // função 3, ir para frente

void frente() {
  digitalWrite(P1_IN1, HIGH);
  digitalWrite(P1_IN2, LOW);

  digitalWrite(P1_IN3, HIGH);
  digitalWrite(P1_IN4, LOW);

  digitalWrite(P2_IN1, HIGH);
  digitalWrite(P2_IN2, LOW);

  digitalWrite(P2_IN3, HIGH);
  digitalWrite(P2_IN4, LOW);
}

  // função 3, ir para frente
  // função 4, ir para tras

void tras() {
  digitalWrite(P1_IN1, LOW);
  digitalWrite(P1_IN2, HIGH);

  digitalWrite(P1_IN3, LOW);
  digitalWrite(P1_IN4, HIGH);

  digitalWrite(P2_IN1, LOW);
  digitalWrite(P2_IN2, HIGH);

  digitalWrite(P2_IN3, LOW);
  digitalWrite(P2_IN4, HIGH);
}

  // função 4, ir para tras
  // função 5, parar

void parar() {
  digitalWrite(P1_IN1, LOW);
  digitalWrite(P1_IN2, LOW);

  digitalWrite(P1_IN3, LOW);
  digitalWrite(P1_IN4, LOW);

  digitalWrite(P2_IN1, LOW);
  digitalWrite(P2_IN2, LOW);

  digitalWrite(P2_IN3, LOW);
  digitalWrite(P2_IN4, LOW);
}

  // função 5, parar
