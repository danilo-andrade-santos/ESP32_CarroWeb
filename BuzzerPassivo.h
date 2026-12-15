#pragma once
#include <Arduino.h>

// Modos disponíveis (mesmos nomes da versão para buzzer ativo)
enum ModoBuzzer {
    BUZZER_DESLIGADO,  // buzzer em silêncio
    BUZZER_MARIO,      // tema do Super Mario Bros com as notas reais (toca uma vez)
    BUZZER_BIPE,       // "bip bip" espaçado, em sequência infinita
    BUZZER_CONTINUO    // bip contínuo: liga e fica ligado até mudar de modo
};

// Biblioteca para buzzer PASSIVO.
// O buzzer passivo não tem oscilador interno: quem define o tom é o microcontrolador,
// enviando um sinal PWM na frequência da nota (ESP32: periférico LEDC | outras placas: tone()).
class BuzzerPassivo {
  public:
    // pino:  GPIO ligado ao buzzer
    // canal: canal LEDC (0 a 7). Só é usado no core ESP32 versão 2.x ou anterior;
    //        no core 3.x o canal é escolhido automaticamente. Troque se outro
    //        periférico (ex.: fita de LED, PWM) já usar o canal 0.
    BuzzerPassivo(uint8_t pino, uint8_t canal = 0);

    // Funções padronizadas
    void iniciar();
    void atualizar(ModoBuzzer modo);
    bool estaOperante();

    // Utilitários
    void tocar(uint16_t frequencia);  // toca uma frequência (Hz) até chamar desligar()
    void desligar();

  private:
    uint8_t _pino;
    uint8_t _canal;
    int _status;                // 0 = OK, 99 = Falha

    // Controle de estado e tempo (sem delay, tudo por millis)
    int _modoAnterior;          // detecta mudança de modo
    unsigned long _tempoAnterior;
    bool _buzzerLigado;

    // Mario
    uint16_t _indiceNota;       // posição atual na melodia
    unsigned long _duracaoNota; // duração total da nota atual (ms)
    bool _musicaTerminada;

    // Bipe
    uint8_t _passoBipe;

    // Funções internas
    void executarMario();
    void iniciarNota();
    void executarBipe();
};
