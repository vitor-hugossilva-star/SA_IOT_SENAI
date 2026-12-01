📚 Bibliotecas Necessárias — Download e Instalação

Para o funcionamento correto do projeto, é necessário instalar as bibliotecas utilizadas no código Arduino.

1. Bibliotecas para baixar
Biblioteca	Autor	Download
Keypad	Mark Stanley e Alexander Brevig	Baixar biblioteca
LiquidCrystal I2C	Frank de Brabander	Baixar biblioteca
DHT sensor library	Adafruit	Baixar biblioteca
Adafruit Unified Sensor	Adafruit	Baixar biblioteca
2. Como instalar na Arduino IDE

Existem duas maneiras de instalar as bibliotecas.

Opção 1 — Pelo Gerenciador de Bibliotecas (recomendado)

Abra a Arduino IDE.
Acesse Ferramentas → Gerenciar Bibliotecas ou clique no ícone de bibliotecas.
Pesquise o nome da biblioteca desejada.
Clique em Install (Instalar).
Repita o procedimento para as demais bibliotecas.

Opção 2 — Baixando os arquivos ZIP

Clique nos links de download da tabela.
Abra a Arduino IDE.
Acesse Sketch → Incluir Biblioteca → Adicionar Biblioteca .ZIP.
Selecione o arquivo ZIP baixado.
Aguarde a instalação.
Repita o processo para cada biblioteca.
⚠️ Importante: a biblioteca Adafruit Unified Sensor é uma dependência da biblioteca DHT da Adafruit. Instale-a também para evitar erros de compilação.
3. Bibliotecas utilizadas no código

Os comandos de inclusão no código (#include) são:

cpp
#include <Keypad.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>


A biblioteca Adafruit Unified Sensor é uma dependência e não precisa necessariamente aparecer como um #include direto no programa.

4. Observação sobre o Tinkercad

Na versão de simulação do projeto, algumas bibliotecas e componentes são diferentes:

O LCD utiliza Adafruit_LiquidCrystal.h.
O sensor de temperatura utilizado é o TMP36, em vez do DHT11.
O controlador do LCD é o MCP23008.

Portanto, não confunda as bibliotecas da simulação com as utilizadas na montagem física.
🔌 Guia Visual de Ligações — Arduino Uno R3
Objetivo: facilitar a montagem do circuito, mostrando exatamente onde conectar cada componente na protoboard e no Arduino Uno R3.
⚡ Antes de começar: alimentação da protoboard

Primeiro, faça as duas conexões principais:

Arduino 5V → trilha vermelha (+) da protoboard.
Arduino GND → trilha azul (−) da protoboard.

Todos os componentes que utilizam alimentação devem ser conectados às respectivas trilhas.

⚠️ Atenção: algumas protoboards possuem trilhas de alimentação divididas ao meio. Verifique se os segmentos estão conectados.
1. 🖥️ Display LCD 16x2 (Módulo I2C atrás dele)

<details>
<summary>Identificação</summary>

O módulo I2C é a plaquinha preta localizada atrás do display LCD. Ele possui 4 pinos na lateral.

</details>

Pino do módulo	Ligar em
GND	→ Trilha GND (−)
VCC	→ Trilha 5V (+)
SDA	→ Pino A4 do Arduino
SCL	→ Pino A5 do Arduino

<details>
<summary>💡 Resumo rápido</summary>

GND = negativo
VCC = positivo
SDA = comunicação de dados
SCL = comunicação de clock

</details>

2. 🌡️ Sensor de Temperatura DHT11 (Caixinha azul de 4 pinos)

Posicionamento: segure o sensor olhando de frente para os furinhos (grade), com as pernas voltadas para baixo.

A numeração deve ser considerada da esquerda para a direita.

Pino do DHT11	Ligar em
Pino 1 (esquerda)	→ Trilha 5V (+)
Pino 2	→ Pino A0 do Arduino
Pino 3	→ Vazio (não conectar nenhum fio)
Pino 4 (direita)	→ Trilha GND (−)
💡 Dica: se tiver um resistor de 10 kΩ, conecte uma ponta ao pino 2 do DHT11 e a outra à trilha 5V (+). Ele funciona como resistor pull-up.
3. 🔴 Módulo Laser (KY-008)

O módulo possui três terminais.

Pino do módulo	Ligar em
S	→ Pino 2 do Arduino
Pino do meio	→ Deixar vazio
−	→ Trilha GND (−)
⚠️ Atenção: se o laser ficar apagado ou fraco, confira primeiro a alimentação e a ligação do módulo. A alternativa de alimentar o terminal S diretamente pelo 5V deve ser utilizada somente se compatível com a especificação do módulo. Não conecte os terminais de forma experimental.
4. ☀️ LDR (Sensor que recebe o Laser) + Resistor de 10 kΩ

O LDR é o sensor responsável por receber a luz do laser.

Importante: o LDR não possui lado certo (+ ou −), mas precisa ser ligado junto com um resistor de 10 kΩ, formando um divisor de tensão.

Esquema de ligação
text
5V (+) ---- [ LDR ] ----+---- [ Resistor 10 kΩ ] ---- GND (-)
                        |
                     Pino A1

Como conectar na protoboard
Primeira perna do LDR: ligue na trilha 5V (+).
Segunda perna do LDR: coloque em uma linha livre da protoboard.
Primeira ponta do resistor de 10 kΩ: coloque na mesma linha da segunda perna do LDR.
Pino A1: conecte um fio nessa mesma linha.
Segunda ponta do resistor: ligue na trilha GND (−).
Resumo das conexões
Componente	Conexão
Primeira perna do LDR	→ 5V (+)
Segunda perna do LDR	→ Linha compartilhada com resistor e A1
Primeira ponta do resistor 10 kΩ	→ Mesma linha do LDR e A1
Segunda ponta do resistor 10 kΩ	→ GND (−)
Fio de leitura	→ Pino A1 do Arduino
💡 Dica importante: enrole um pequeno tubinho de fita isolante ou papel preto ao redor do LDR, deixando a abertura apontada diretamente para o laser. Isso ajuda a bloquear a luz da sala e evita interferências na leitura.
5. 🔊 Buzzer (Alarme Sonoro)

O buzzer possui dois terminais. Observe o tamanho das pernas ou a identificação de polaridade.

Pino do buzzer	Ligar em
+ (perna mais comprida ou marcada com +)	→ Pino 12 do Arduino
− (perna mais curta)	→ Trilha GND (−)

O buzzer será acionado quando o sistema detectar a interrupção da barreira laser.

6. 🔢 Teclado Matricial 3x4 (7 fios)

Posicionamento: coloque o teclado de frente para você, com os números 1, 2, 3... voltados para sua direção e a fita/conector para baixo.

Os sete furos devem ser conectados da esquerda para a direita, seguindo exatamente esta ordem:

Furo	Identificação	Ligar no Arduino
1º	Linha 1, 2, 3	Pino 4
2º	Linha 4, 5, 6	Pino 10
3º	Linha 7, 8, 9	Pino 9
4º	Linha *, 0, #	Pino 8
5º	Coluna 1, 4, 7, *	Pino 7
6º	Coluna 2, 5, 8, 0	Pino 6
7º	Coluna 3, 6, 9, #	Pino 5
⚠️ Atenção: não inverta a ordem dos sete fios. A posição de cada conexão é importante para que as teclas sejam reconhecidas corretamente.
✅ Conferência Final das Ligações

Antes de ligar o Arduino, confira todas as conexões:

Componente	Pinos utilizados
LCD I2C	A4, A5, 5V, GND
DHT11	A0, 5V, GND
Laser KY-008	2, GND
LDR + resistor	A1, 5V, GND
Buzzer	12, GND
Teclado 3x4	4, 10, 9, 8, 7, 6, 5

Pronto! Com essas conexões realizadas, o circuito estará montado conforme a pinagem definida para o projeto Casa Inteligente com Arduino.
