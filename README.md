# ESP32_CarroWeb 🚗

Carrinho de controle remoto feito com ESP32 (o "Carrito Dioguitos"). É um brinquedo, mas bem divertido:
a própria ESP32 cria uma rede Wi-Fi e entrega um site para controlar o carrinho pelo celular.

## O que ele faz

- Anda para frente, para trás e gira para os dois lados (4 motores, 2 pontes H)
- Buzina (segurar o botão)
- Música (tema do Mario no buzzer), farol e efeito rainbow na fita de LED
- Velocidade pelo potenciômetro ou, se preferir, por um slider no site (0 a 150)
- Mensagens no display LCD 16x2

## Como usar

1. Instale as bibliotecas **LiquidCrystal_I2C** e **Adafruit NeoPixel** na Arduino IDE.
2. Abra `ESP32_CarroWeb.ino` e envie para a ESP32.
3. No celular, conecte na rede Wi-Fi **Carrito Dioguitos** (senha `12345678`).
4. Abra `http://192.168.4.1` no navegador.

> Troque a senha do Wi-Fi em `CarritoWeb.h` se for usar fora de casa.

## Pinos

| Peça | Pino |
|---|---|
| Ponte H 1 (ENA, IN1, IN2, IN3, IN4, ENB) | 32, 33, 25, 26, 14, 27 |
| Ponte H 2 (ENA, IN1, IN2, IN3, IN4, ENB) | 23, 19, 18, 17, 16, 4 |
| LCD I2C (SDA, SCL) | 21, 22 |
| Potenciômetro | 34 |
| Buzzer passivo | 13 |
| Fita de LED (4 LEDs) | 5 |

## Arquivos

| Arquivo | Função |
|---|---|
| `ESP32_CarroWeb.ino` | Programa principal: motores, LEDs, buzzer e LCD |
| `CarritoWeb.h / .cpp` | Wi-Fi, servidor e cliques do site (o programa só lê as variáveis públicas) |
| `BuzzerPassivo.h / .cpp` | Buzzer passivo (bip, bip contínuo e música) |
| `FitaLed.h / .cpp` | Fita de LED (cores, piscar e rainbow) |
| `PaginaWeb.h` | O site já compactado, guardado na flash da ESP32 (gerado automaticamente) |
| `site/` | **O site em HTML, CSS e JavaScript legíveis** |
| `tools/gerar_PaginaWeb.py` | Transforma o `site/` no `PaginaWeb.h` |

## Ver o site no computador

Abra `site/index.html` no navegador para ver o visual e ler o código.
Sem a ESP32 por perto ele mostra "reconectando…", porque não tem ninguém para responder.

## Mexeu no site?

Edite os arquivos dentro de `site/` e rode, na pasta do projeto:

```
python3 tools/gerar_PaginaWeb.py
```

Isso atualiza o `PaginaWeb.h`. Depois é só enviar o programa para a ESP32 de novo.
