🏠 Casa Inteligente com Arduino — Sistema de Segurança e Climatização

Projeto prático desenvolvido para a unidade curricular de IoT (Internet das Coisas) / Sistemas Embarcados do Curso Técnico do SENAI, utilizando Arduino Uno R3, aplicado em uma maquete residencial e validado previamente em simulação no Tinkercad.

📋 Sobre o Projeto

O sistema simula duas funcionalidades essenciais de automação residencial, integrando segurança e climatização em uma única solução de Casa Inteligente (Smart Home).

1. 🌡️ Climatização Automática (Ar-Condicionado Inteligente)
O sensor DHT11 monitora continuamente a temperatura ambiente e a exibe em tempo real no Display LCD 16x2 com módulo I2C.
Ao atingir ou ultrapassar a temperatura limite configurada (32 °C na maquete física / 28 °C na simulação), o sistema aciona automaticamente o modo de refrigeração (AR:ON).
Durante a refrigeração, a temperatura exibida diminui gradualmente até atingir 20 °C, permanecendo estabilizada (20C FIXO).
A tecla # do teclado permite ligar ou desligar manualmente o ar-condicionado a qualquer momento.
2. 🔐 Segurança Residencial (Barreira Laser + Senha)
Um conjunto formado pelo Módulo Laser KY-008 e pelo Sensor LDR, posicionado na porta de entrada, monitora a passagem de pessoas.
Quando o feixe de luz é interrompido, o sistema identifica uma possível invasão.
O display LCD apresenta o alerta INVASAO! e o Buzzer é acionado de maneira intermitente, com frequência de 440 Hz.
O alarme só pode ser desativado mediante a digitação da senha correta: 1234.
A tecla * permite apagar os números digitados em caso de erro.
🧰 Componentes Utilizados
Componente	Função no Projeto	Observações
Arduino Uno R3	Microcontrolador principal	Processamento dos sensores e atuadores
Teclado Matricial 3x4	Entrada de senha e controle manual	1234 desarma alarme; * limpa; # controla o ar
Display LCD 16x2 (I2C)	Interface visual	Exibe temperatura, status do ar e alertas
Sensor de Temperatura DHT11	Leitura térmica digital	Acionamento automático da climatização
Sensor LDR + Módulo Laser KY-008	Barreira óptica na porta	Detecção de passagem e invasão
Buzzer Passivo (Piezo)	Sinalização sonora	Alerta sonoro de 440 Hz
Resistores	Apoio ao circuito	10 kΩ para divisor de tensão do LDR e pull-up opcional do DHT11; 220 Ω opcional para o buzzer
Protoboard e jumpers	Montagem do circuito	Distribuição de energia e conexões
🔌 Resumo da Pinagem (Arduino Uno R3)

A tabela apresenta todas as conexões utilizadas na montagem física do projeto.

Componente	Pino / Terminal do Componente	Pino no Arduino / Alimentação
Display LCD 16x2 I2C	GND / VCC / SDA / SCL	GND / 5V / A4 / A5
Sensor DHT11	Pino 1 (+) / Pino 2 (Dados) / Pino 3 / Pino 4 (−)	5V / A0 / Sem conexão / GND
Módulo Laser KY-008	S / Pino do meio / −	2 / Sem conexão / GND
LDR (Porta)	Terminal 1 / Terminal 2	5V / A1 (com resistor de 10 kΩ para GND)
Buzzer	Positivo (+) / Negativo (−)	12 / GND
Teclado 3x4	Linhas 1 a 4	4, 10, 9, 8
Teclado 3x4	Colunas 1 a 3	7, 6, 5
🛠️ Guia de Montagem Passo a Passo
Antes de começar: distribuição de energia (5V e GND)

Como vários componentes utilizam alimentação de 5V e GND, recomenda-se utilizar as trilhas de alimentação da protoboard.

Ligue o pino 5V do Arduino à trilha vermelha (+) da protoboard.
Ligue o pino GND do Arduino à trilha azul (−) da protoboard.
Conecte os componentes às respectivas trilhas de alimentação.
⚠️ Atenção: algumas protoboards possuem trilhas de alimentação divididas ao meio. Caso isso aconteça, faça uma conexão entre os segmentos para garantir a distribuição correta de energia.
1. Display LCD 16x2 com módulo I2C

O módulo I2C fica localizado na parte traseira do display e possui quatro pinos de conexão.

Pino do Módulo	Conexão
GND	Trilha GND (−)
VCC	Trilha 5V (+)
SDA	Pino A4 do Arduino
SCL	Pino A5 do Arduino
2. Sensor de Temperatura DHT11

Segure o sensor olhando de frente para a grade, com as pernas voltadas para baixo. A numeração dos pinos deve ser considerada da esquerda para a direita.

Pino do DHT11	Conexão
1 — Esquerda	Trilha 5V (+)
2 — Dados	Pino A0 do Arduino
3	Sem conexão
4 — Direita	Trilha GND (−)
💡 Dica: caso necessário, utilize um resistor de 10 kΩ entre o pino 2 (Dados) e a trilha 5V como resistor pull-up.
3. Módulo Laser KY-008
Pino do Módulo	Conexão
S	Pino 2 do Arduino
Pino do meio	Sem conexão
−	Trilha GND (−)
💡 Dica: se o laser ficar apagado ou apresentar intensidade insuficiente, confira a alimentação e as especificações do módulo. Não utilize um pino de sinal como fonte de alimentação sem verificar seus limites elétricos.
4. Sensor LDR e Resistor de 10 kΩ

O LDR não possui polaridade. Ele deve ser conectado com um resistor de 10 kΩ para formar um divisor de tensão.

Esquema de ligação:

text
5V (+) ---- [ LDR ] ----+---- [ Resistor 10 kΩ ] ---- GND (-)
                        |
                     Pino A1


Passo a passo:

Ligue uma das pernas do LDR ao 5V.
Ligue a outra perna do LDR à mesma linha da protoboard que uma das pontas do resistor de 10 kΩ.
Dessa mesma linha, conecte um fio ao pino A1 do Arduino.
Ligue a outra ponta do resistor ao GND.
💡 Dica: coloque um pequeno tubo de fita isolante ou papel preto ao redor do LDR, direcionando sua abertura para o laser. Isso ajuda a bloquear a interferência da iluminação ambiente.
5. Buzzer Passivo (Piezo)
Pino do Buzzer	Conexão
Positivo (+) — perna maior ou identificada	Pino 12 do Arduino
Negativo (−) — perna menor	Trilha GND (−)

O buzzer é responsável pela emissão do alerta sonoro quando a barreira laser é interrompida.

6. Teclado Matricial 3x4

Com o teclado de frente, os números voltados para você e a fita/conector para baixo, conecte os sete terminais da esquerda para a direita.

Furo	Linha ou Coluna	Conexão
1º	Linha 1, 2, 3	Pino 4 do Arduino
2º	Linha 4, 5, 6	Pino 10 do Arduino
3º	Linha 7, 8, 9	Pino 9 do Arduino
4º	Linha *, 0, #	Pino 8 do Arduino
5º	Coluna 1, 4, 7, *	Pino 7 do Arduino
6º	Coluna 2, 5, 8, 0	Pino 6 do Arduino
7º	Coluna 3, 6, 9, #	Pino 5 do Arduino
📚 Bibliotecas Necessárias (Arduino IDE)

Para compilar o código, é necessário instalar as bibliotecas utilizadas nos comandos #include.

Das quatro bibliotecas incluídas no código, instale as seguintes três pelo Gerenciador de Bibliotecas da Arduino IDE.

Atalho: Ctrl + Shift + I

Biblioteca	Autor	Finalidade
Keypad	Mark Stanley e Alexander Brevig	Comunicação com o teclado matricial
LiquidCrystal I2C	Frank de Brabander	Controle do display LCD com I2C
DHT sensor library	Adafruit	Leitura do sensor de temperatura DHT11
Dependência adicional

Ao instalar a biblioteca DHT sensor library, o Gerenciador de Bibliotecas poderá solicitar a instalação da dependência:

Adafruit Unified Sensor

Clique em Install all / Instalar todas para instalar as dependências necessárias.

Nota sobre a simulação no Tinkercad

A versão utilizada na simulação em navegador apresenta algumas diferenças em relação à montagem física:

Utiliza o controlador MCP23008 no LCD.
Utiliza o sensor analógico TMP36 no lugar do DHT11.
Utiliza a biblioteca Adafruit_LiquidCrystal.h no lugar de LiquidCrystal_I2C.h.
Utiliza teclado.setDebounceTime(1) para melhorar a resposta do teclado.

Portanto, o código da simulação e o código da montagem física podem apresentar diferenças nas bibliotecas e na leitura dos sensores.

⚙️ Como Usar na Prática
1. Clonar ou baixar o repositório

Abra o terminal e execute:

bash
git clone https://github.com/SEU-USUARIO/NOME-DO-REPOSITORIO.git


Substitua SEU-USUARIO e NOME-DO-REPOSITORIO pelos dados reais do repositório.

2. Abrir o projeto
Abra a Arduino IDE.
Localize e abra o arquivo .ino do projeto.
Certifique-se de que todas as bibliotecas necessárias estejam instaladas.
3. Configurar a placa

Na Arduino IDE, acesse:

Ferramentas → Placa → Arduino Uno
Ferramentas → Porta → Selecione a porta correspondente ao Arduino
4. Enviar o código

Clique no botão Upload para compilar e enviar o programa ao Arduino Uno R3.

5. Realizar a calibração da maquete

Após a montagem e inicialização do sistema, confira os seguintes pontos:

Display LCD:

Caso o LCD acenda, mas não apresente caracteres, ajuste o potenciômetro azul de contraste localizado atrás do módulo I2C.
Caso necessário, verifique o endereço I2C do display. Os endereços mais comuns são 0x27 e 0x3F.

Barreira laser:

Alinhe o laser diretamente com o LDR instalado na porta.
Utilize um tubo opaco ao redor do LDR para reduzir a interferência da iluminação ambiente.
Se necessário, ajuste a constante LIMITE_LUZ de acordo com as leituras observadas no Monitor Serial.

Temperatura:

Ajuste a constante TEMP_LIMITE conforme a temperatura ambiente e as condições da apresentação.
Considere que a configuração da maquete física utiliza 32 °C, enquanto a simulação utiliza 28 °C.
🎮 Comandos do Sistema

O teclado matricial 3x4 permite controlar as principais funcionalidades do projeto.

Tecla	Função
1 2 3 4	Senha correta para desativar o alarme
*	Apaga os números digitados da senha
#	Liga ou desliga manualmente o ar-condicionado

Senha padrão do sistema: 1234

🔗 Simulação no Tinkercad

O projeto foi previamente validado em ambiente de simulação utilizando a plataforma Tinkercad.

Link do circuito: Inserir link da simulação aqui

Substitua o link acima pelo endereço específico do circuito compartilhado no Tinkercad.
👥 Equipe — Curso Técnico SENAI

Projeto desenvolvido em equipe como atividade prática da unidade curricular de IoT / Sistemas Embarcados.

Integrante	Responsabilidade
[Nome do Integrante 1]	Programação / Montagem
[Nome do Integrante 2]	Maquete / Documentação
[Nome do Integrante 3]	Circuito / Testes
📄 Licença

Este projeto está licenciado sob a GNU General Public License v3.0 (GPL-3.0).

Consulte o arquivo LICENSE para obter mais informações sobre os termos de uso, distribuição e modificação do projeto.

🚀 Considerações Finais

O projeto Casa Inteligente com Arduino demonstra, na prática, a aplicação dos conceitos de Internet das Coisas (IoT) e Sistemas Embarcados em uma solução de automação residencial.

A integração entre sensores, atuadores e interface de controle permite demonstrar duas funcionalidades importantes de uma residência inteligente:

Segurança: monitoramento de acesso por barreira óptica, identificação de interrupção do feixe laser e acionamento de alarme com proteção por senha.
Conforto: monitoramento da temperatura ambiente e controle automático ou manual do sistema de climatização.

Além de aplicar conhecimentos de programação e eletrônica, o projeto proporciona experiência prática com montagem de circuitos, integração de componentes, testes e simulação de sistemas embarcados.

Desenvolvido para fins educacionais — Curso Técnico SENAI.
