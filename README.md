# ESP32_CarroWeb 🚗

Carrinho de controle remoto feito com ESP32 (o "Carrito Dioguitos"). É um carrinho de controle remoto, 
desenvolvido nas férias de final de ano para divertir crianças:
a própria ESP32 cria uma rede Wi-Fi e entrega um site para controlar o carrinho pelo celular.

<img height="330" alt="Foto_Frente_CarroESP32" src="https://github.com/user-attachments/assets/0848e6fc-4f82-48a8-b7fa-6ee6028c9c8f" />
<img height="330" alt="Foto_Lateral_CarroESP32" src="https://github.com/user-attachments/assets/3595b05d-cfa0-400c-981b-58730c59ab9a" />
<img height="330" alt="Foto_Interna_CarroESP32" src="https://github.com/user-attachments/assets/483379c4-7c30-4fb3-b17c-f4bab7cb6c17" />

## Video do Funcionamento

[video de funcionamento do carro no youtube](https://youtu.be/TRIMNn2uGRE)

## O que ele faz

- Anda para frente, para trás e gira para os dois lados (4 motores, 2 pontes H)
- Buzina (segurar o botão)
- Música (tema do Mario no buzzer), farol e efeito rainbow na fita de LED
- Velocidade pelo potenciômetro ou, se preferir, por um slider no site (0 a 150)
- Mensagens no display LCD 16x2

<img height="350" alt="Foto_Frente_Ligada_CarroESP32" src="https://github.com/user-attachments/assets/58b972f1-161c-419b-a339-2cd863f13b33" />
<img height="350" alt="Foto_Tras_Ligada_CarroESP32" src="https://github.com/user-attachments/assets/9682a08b-9f03-4182-9cdd-7aaaa402b82d" />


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

<img width="450" alt="Imagem_Site_CarroESP32" src="https://github.com/user-attachments/assets/7d0b4be2-16e9-4779-9249-45b7877664cf" />

