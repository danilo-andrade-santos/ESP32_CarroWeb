#include "BuzzerPassivo.h"

// ---------------- Compatibilidade com o core do ESP32 ----------------
// Core 3.x usa ledcAttach(pino, ...) e ledcWriteTone(pino, ...)
// Core 2.x usa ledcSetup(canal, ...), ledcAttachPin(pino, canal) e ledcWriteTone(canal, ...)
#if defined(ESP_ARDUINO_VERSION_MAJOR) && (ESP_ARDUINO_VERSION_MAJOR >= 3)
  #define BUZZER_LEDC_V3
#endif

#define BUZZER_PWM_FREQ_INICIAL  2000  // frequência só para configurar o canal (Hz)
#define BUZZER_PWM_RESOLUCAO     8     // bits de resolução do PWM

// ---------------- Ajustes do tema do Mario ----------------
#define MARIO_TEMPO 200  // quanto maior, mais rápido (igual ao código original)

// ---------------- Ajustes do "bip bip" ----------------
#define BIPE_FREQUENCIA     2000  // tom do bip (Hz) - módulos passivos costumam soar bem entre 2000 e 4000
#define BIPE_DURACAO_BIP    150   // tempo de cada bip (ms)
#define BIPE_PAUSA_CURTA    150   // pausa entre os dois bips (ms)
#define BIPE_PAUSA_LONGA    1000  // pausa entre cada "bip bip" (ms) - aumente para ficar menos irritante

// ---------------- Ajustes do bip contínuo ----------------
#define CONTINUO_FREQUENCIA 2000  // tom do bip contínuo (Hz)

// ---------------- Frequências das notas (Hz) ----------------
#define PAUSA      0
#define NOTA_C4    262
#define NOTA_D4    294
#define NOTA_E4    330
#define NOTA_G4    392
#define NOTA_GS4   415
#define NOTA_A4    440
#define NOTA_AS4   466
#define NOTA_B4    494
#define NOTA_C5    523
#define NOTA_D5    587
#define NOTA_DS5   622
#define NOTA_E5    659
#define NOTA_F5    698
#define NOTA_FS5   740
#define NOTA_G5    784
#define NOTA_A5    880

// Melodia do Super Mario Bros (tema de Koji Kondo, adaptado do código de Robson Couto)
// Como o buzzer é passivo, agora a melodia tem as notas de verdade.
// Cada item vem em pares: {frequência em Hz (PAUSA = silêncio), duração}
// Duração: 4 = semínima, 8 = colcheia, etc. Negativo = nota pontuada (+50%)
const int16_t melodia[] = {
  NOTA_E5,8, NOTA_E5,8, PAUSA,8, NOTA_E5,8, PAUSA,8, NOTA_C5,8, NOTA_E5,8, //1
  NOTA_G5,4, PAUSA,4, NOTA_G4,8, PAUSA,4,
  NOTA_C5,-4, NOTA_G4,8, PAUSA,4, NOTA_E4,-4, // 3
  NOTA_A4,4, NOTA_B4,4, NOTA_AS4,8, NOTA_A4,4,
  NOTA_G4,-8, NOTA_E5,-8, NOTA_G5,-8, NOTA_A5,4, NOTA_F5,8, NOTA_G5,8,
  PAUSA,8, NOTA_E5,4, NOTA_C5,8, NOTA_D5,8, NOTA_B4,-4,
  NOTA_C5,-4, NOTA_G4,8, PAUSA,4, NOTA_E4,-4, // repeats from 3
  NOTA_A4,4, NOTA_B4,4, NOTA_AS4,8, NOTA_A4,4,
  NOTA_G4,-8, NOTA_E5,-8, NOTA_G5,-8, NOTA_A5,4, NOTA_F5,8, NOTA_G5,8,
  PAUSA,8, NOTA_E5,4, NOTA_C5,8, NOTA_D5,8, NOTA_B4,-4,

  PAUSA,4, NOTA_G5,8, NOTA_FS5,8, NOTA_F5,8, NOTA_DS5,4, NOTA_E5,8,//7
  PAUSA,8, NOTA_GS4,8, NOTA_A4,8, NOTA_C4,8, PAUSA,8, NOTA_A4,8, NOTA_C5,8, NOTA_D5,8,
  PAUSA,4, NOTA_DS5,4, PAUSA,8, NOTA_D5,-4,
  NOTA_C5,2, PAUSA,2,

  PAUSA,4, NOTA_G5,8, NOTA_FS5,8, NOTA_F5,8, NOTA_DS5,4, NOTA_E5,8,//repeats from 7
  PAUSA,8, NOTA_GS4,8, NOTA_A4,8, NOTA_C4,8, PAUSA,8, NOTA_A4,8, NOTA_C5,8, NOTA_D5,8,
  PAUSA,4, NOTA_DS5,4, PAUSA,8, NOTA_D5,-4,
  NOTA_C5,2, PAUSA,2,

  NOTA_C5,8, NOTA_C5,4, NOTA_C5,8, PAUSA,8, NOTA_C5,8, NOTA_D5,4,//11
  NOTA_E5,8, NOTA_C5,4, NOTA_A4,8, NOTA_G4,2,

  NOTA_C5,8, NOTA_C5,4, NOTA_C5,8, PAUSA,8, NOTA_C5,8, NOTA_D5,8, NOTA_E5,8,//13
  PAUSA,1,
  NOTA_C5,8, NOTA_C5,4, NOTA_C5,8, PAUSA,8, NOTA_C5,8, NOTA_D5,4,
  NOTA_E5,8, NOTA_C5,4, NOTA_A4,8, NOTA_G4,2,
  NOTA_E5,8, NOTA_E5,8, PAUSA,8, NOTA_E5,8, PAUSA,8, NOTA_C5,8, NOTA_E5,4,
  NOTA_G5,4, PAUSA,4, NOTA_G4,4, PAUSA,4,
  NOTA_C5,-4, NOTA_G4,8, PAUSA,4, NOTA_E4,-4, // 19

  NOTA_A4,4, NOTA_B4,4, NOTA_AS4,8, NOTA_A4,4,
  NOTA_G4,-8, NOTA_E5,-8, NOTA_G5,-8, NOTA_A5,4, NOTA_F5,8, NOTA_G5,8,
  PAUSA,8, NOTA_E5,4, NOTA_C5,8, NOTA_D5,8, NOTA_B4,-4,

  NOTA_C5,-4, NOTA_G4,8, PAUSA,4, NOTA_E4,-4, // repeats from 19
  NOTA_A4,4, NOTA_B4,4, NOTA_AS4,8, NOTA_A4,4,
  NOTA_G4,-8, NOTA_E5,-8, NOTA_G5,-8, NOTA_A5,4, NOTA_F5,8, NOTA_G5,8,
  PAUSA,8, NOTA_E5,4, NOTA_C5,8, NOTA_D5,8, NOTA_B4,-4,

  NOTA_E5,8, NOTA_C5,4, NOTA_G4,8, PAUSA,4, NOTA_GS4,4,//23
  NOTA_A4,8, NOTA_F5,4, NOTA_F5,8, NOTA_A4,2,
  NOTA_D5,-8, NOTA_A5,-8, NOTA_A5,-8, NOTA_A5,-8, NOTA_G5,-8, NOTA_F5,-8,

  NOTA_E5,8, NOTA_C5,4, NOTA_A4,8, NOTA_G4,2, //26
  NOTA_E5,8, NOTA_C5,4, NOTA_G4,8, PAUSA,4, NOTA_GS4,4,
  NOTA_A4,8, NOTA_F5,4, NOTA_F5,8, NOTA_A4,2,
  NOTA_B4,8, NOTA_F5,4, NOTA_F5,8, NOTA_F5,-8, NOTA_E5,-8, NOTA_D5,-8,
  NOTA_C5,8, NOTA_E4,4, NOTA_E4,8, NOTA_C4,2,

  NOTA_E5,8, NOTA_C5,4, NOTA_G4,8, PAUSA,4, NOTA_GS4,4,//repeats from 23
  NOTA_A4,8, NOTA_F5,4, NOTA_F5,8, NOTA_A4,2,
  NOTA_D5,-8, NOTA_A5,-8, NOTA_A5,-8, NOTA_A5,-8, NOTA_G5,-8, NOTA_F5,-8,

  NOTA_E5,8, NOTA_C5,4, NOTA_A4,8, NOTA_G4,2, //26
  NOTA_E5,8, NOTA_C5,4, NOTA_G4,8, PAUSA,4, NOTA_GS4,4,
  NOTA_A4,8, NOTA_F5,4, NOTA_F5,8, NOTA_A4,2,
  NOTA_B4,8, NOTA_F5,4, NOTA_F5,8, NOTA_F5,-8, NOTA_E5,-8, NOTA_D5,-8,
  NOTA_C5,8, NOTA_E4,4, NOTA_E4,8, NOTA_C4,2,
  NOTA_C5,8, NOTA_C5,4, NOTA_C5,8, PAUSA,8, NOTA_C5,8, NOTA_D5,8, NOTA_E5,8,
  PAUSA,1,

  NOTA_C5,8, NOTA_C5,4, NOTA_C5,8, PAUSA,8, NOTA_C5,8, NOTA_D5,4, //33
  NOTA_E5,8, NOTA_C5,4, NOTA_A4,8, NOTA_G4,2,
  NOTA_E5,8, NOTA_E5,8, PAUSA,8, NOTA_E5,8, PAUSA,8, NOTA_C5,8, NOTA_E5,4,
  NOTA_G5,4, PAUSA,4, NOTA_G4,4, PAUSA,4,
  NOTA_E5,8, NOTA_C5,4, NOTA_G4,8, PAUSA,4, NOTA_GS4,4,
  NOTA_A4,8, NOTA_F5,4, NOTA_F5,8, NOTA_A4,2,
  NOTA_D5,-8, NOTA_A5,-8, NOTA_A5,-8, NOTA_A5,-8, NOTA_G5,-8, NOTA_F5,-8,

  NOTA_E5,8, NOTA_C5,4, NOTA_A4,8, NOTA_G4,2, //40
  NOTA_E5,8, NOTA_C5,4, NOTA_G4,8, PAUSA,4, NOTA_GS4,4,
  NOTA_A4,8, NOTA_F5,4, NOTA_F5,8, NOTA_A4,2,
  NOTA_B4,8, NOTA_F5,4, NOTA_F5,8, NOTA_F5,-8, NOTA_E5,-8, NOTA_D5,-8,
  NOTA_C5,8, NOTA_E4,4, NOTA_E4,8, NOTA_C4,2,

  //game over sound
  NOTA_C5,-4, NOTA_G4,-4, NOTA_E4,4, //45
  NOTA_A4,-8, NOTA_B4,-8, NOTA_A4,-8, NOTA_GS4,-8, NOTA_AS4,-8, NOTA_GS4,-8,
  NOTA_G4,8, NOTA_D4,8, NOTA_E4,-2
};

const uint16_t TOTAL_NOTAS = sizeof(melodia) / sizeof(melodia[0]) / 2;

// Duração de uma nota inteira em ms
const unsigned long NOTA_INTEIRA = (60000UL * 4) / MARIO_TEMPO;

// Duração de cada passo do bipe: {bip, pausa curta, bip, pausa longa}
const unsigned long passosBipe[4] = {
    BIPE_DURACAO_BIP,
    BIPE_PAUSA_CURTA,
    BIPE_DURACAO_BIP,
    BIPE_PAUSA_LONGA
};

BuzzerPassivo::BuzzerPassivo(uint8_t pino, uint8_t canal) {
    _pino = pino;
    _canal = canal;
    _status = 0; // 0 = OK, 99 = Falha

    _modoAnterior = -1;
    _tempoAnterior = 0;
    _buzzerLigado = false;

    _indiceNota = 0;
    _duracaoNota = 0;
    _musicaTerminada = false;

    _passoBipe = 0;
}

void BuzzerPassivo::iniciar() {
#if defined(ESP32)
  #if defined(BUZZER_LEDC_V3)
    // Core 3.x: o canal LEDC é associado ao pino automaticamente
    if (!ledcAttach(_pino, BUZZER_PWM_FREQ_INICIAL, BUZZER_PWM_RESOLUCAO)) {
        _status = 99; // não conseguiu reservar um canal PWM
        return;
    }
  #else
    // Core 2.x: configura o canal e liga o pino a ele
    ledcSetup(_canal, BUZZER_PWM_FREQ_INICIAL, BUZZER_PWM_RESOLUCAO);
    ledcAttachPin(_pino, _canal);
  #endif
#else
    // Outras placas usam tone()/noTone()
    pinMode(_pino, OUTPUT);
#endif
    desligar();
}

bool BuzzerPassivo::estaOperante() {
    return (_status != 99);
}

// Toca uma frequência (Hz) com 50% de duty. Fica tocando até chamar desligar()
void BuzzerPassivo::tocar(uint16_t frequencia) {
    if (frequencia == 0) {
        desligar();
        return;
    }
#if defined(ESP32)
  #if defined(BUZZER_LEDC_V3)
    ledcWriteTone(_pino, frequencia);
  #else
    ledcWriteTone(_canal, frequencia);
  #endif
#else
    tone(_pino, frequencia);
#endif
    _buzzerLigado = true;
}

// Frequência 0 = pino parado em nível baixo (não passa corrente contínua pelo buzzer)
void BuzzerPassivo::desligar() {
#if defined(ESP32)
  #if defined(BUZZER_LEDC_V3)
    ledcWriteTone(_pino, 0);
  #else
    ledcWriteTone(_canal, 0);
  #endif
#else
    noTone(_pino);
#endif
    _buzzerLigado = false;
}

void BuzzerPassivo::atualizar(ModoBuzzer modo) {
    if (!estaOperante()) return;

    // Se mudou o modo, recomeça tudo do zero
    if ((int)modo != _modoAnterior) {
        _modoAnterior = (int)modo;
        desligar();

        _indiceNota = 0;
        _musicaTerminada = false;
        _passoBipe = 0;

        if (modo == BUZZER_MARIO) {
            iniciarNota();
        } else if (modo == BUZZER_BIPE) {
            tocar(BIPE_FREQUENCIA);
            _tempoAnterior = millis();
        } else if (modo == BUZZER_CONTINUO) {
            tocar(CONTINUO_FREQUENCIA); // liga uma vez e não precisa mais mexer
        }
        return;
    }

    switch (modo) {
        case BUZZER_DESLIGADO: break; // já está desligado
        case BUZZER_MARIO:     executarMario(); break;
        case BUZZER_BIPE:      executarBipe();  break;
        case BUZZER_CONTINUO:  break; // já está ligado, fica assim até mudar de modo
        default:               desligar(); _status = 99; break;
    }
}

// Prepara e começa a tocar a nota atual
void BuzzerPassivo::iniciarNota() {
    uint16_t frequencia = melodia[_indiceNota * 2];
    int divisor = melodia[_indiceNota * 2 + 1];

    _duracaoNota = NOTA_INTEIRA / abs(divisor);
    if (divisor < 0) {
        _duracaoNota = _duracaoNota * 3 / 2; // nota pontuada: +50%
    }

    _tempoAnterior = millis();

    if (frequencia != PAUSA) {
        tocar(frequencia);
    } else {
        desligar();
    }
}

void BuzzerPassivo::executarMario() {
    if (_musicaTerminada) return;

    unsigned long decorrido = millis() - _tempoAnterior;

    if (decorrido >= _duracaoNota) {
        // Passa para a próxima nota
        _indiceNota++;
        if (_indiceNota >= TOTAL_NOTAS) {
            desligar();
            _musicaTerminada = true; // toca uma vez só (para repetir, troque de modo e volte)
            return;
        }
        iniciarNota();
    } else if (_buzzerLigado && decorrido >= (_duracaoNota * 9) / 10) {
        // Toca só 90% da nota e deixa 10% de pausa (separa notas repetidas)
        desligar();
    }
}

void BuzzerPassivo::executarBipe() {
    if (millis() - _tempoAnterior < passosBipe[_passoBipe]) return;

    _tempoAnterior = millis();
    _passoBipe = (_passoBipe + 1) % 4;

    // Passos 0 e 2 = bip ligado | passos 1 e 3 = pausa
    if (_passoBipe == 0 || _passoBipe == 2) {
        tocar(BIPE_FREQUENCIA);
    } else {
        desligar();
    }
}
