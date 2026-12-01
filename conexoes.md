🔌 GUIA RÁPIDO DE CONEXÕES — ARDUINO UNO R3
IMPORTANTE: antes de começar, conecte o 5V do Arduino na trilha vermelha (+) e o GND na trilha azul (−) da protoboard.
1. 🖥️ DISPLAY LCD 16x2 (Módulo I2C)

Identificação: plaquinha preta atrás do display, com 4 pinos laterais.

PINO	CONEXÃO
GND	➜ GND (−)
VCC	➜ 5V (+)
SDA	➜ A4
SCL	➜ A5
2. 🌡️ SENSOR DHT11 (Caixinha azul)

Posicionamento: olhando de frente para a grade, com as pernas para baixo. Numeração da esquerda para a direita.

PINO	CONEXÃO
1 (esquerda)	➜ 5V (+)
2	➜ A0
3	➜ VAZIO (não conectar)
4 (direita)	➜ GND (−)

💡 Dica: resistor de 10 kΩ entre o pino 2 e o 5V (pull-up), se necessário.

3. 🔴 MÓDULO LASER KY-008
PINO	CONEXÃO
S	➜ Pino 2
Pino do meio	➜ VAZIO
−	➜ GND (−)

⚠️ Atenção: confira a alimentação do módulo se o laser não acender. Não conecte o terminal S diretamente ao 5V sem verificar a especificação elétrica do módulo.

4. ☀️ SENSOR LDR + RESISTOR 10 kΩ

O LDR não possui polaridade! Ele precisa ser ligado com um resistor de 10 kΩ.

Esquema de conexão
text
5V (+) ---- [ LDR ] ----+---- [ RESISTOR 10 kΩ ] ---- GND (-)
                        |
                       A1

COMPONENTE	CONEXÃO
1ª perna do LDR	➜ 5V (+)
2ª perna do LDR	➜ Mesma linha do resistor e A1
1ª ponta do resistor 10 kΩ	➜ **Mesma linha do
