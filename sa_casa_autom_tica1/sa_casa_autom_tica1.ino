#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); // Se ligar a luz mas não aparecer texto, tente 0x3F

const int Temp = A0;        // Pino DATA do DHT11 (pino 2 do sensor azul)
const int SensorPorta = A1; // LDR apontado para o laser
const int Buzzer = 12;
const int PinoLaser = 2;    // Pino S do módulo laser

#define DHTTYPE DHT11
DHT dht(Temp, DHTTYPE);

const byte TecladoL = 4;
const byte TecladoC = 3;

char teclas[TecladoL][TecladoC] = {
  {'1','2','3'},
  {'4','5','6'},
  {'7','8','9'},
  {'*','0','#'}
};

byte pinosLinhas[TecladoL] = {4, 10, 9, 8}; // Pino 11 substituído pelo 4
byte pinosColunas[TecladoC] = {7, 6, 5};

Keypad teclado = Keypad(makeKeymap(teclas), pinosLinhas, pinosColunas, TecladoL, TecladoC);

const int LIMITE_LUZ = 500; // Ajuste olhando "Luz(A1)" no Monitor Serial (9600)
const int TEMP_LIMITE = 28;
const int TEMP_ALVO = 20;

const unsigned long TEMPO_ESPERA_ALARME = 10000UL; // 10s para digitar senha após corte
const unsigned long TEMPO_SAIDA_ARMAR = 10000UL;   // 10s para sair após apertar '*'
const unsigned long TIMEOUT_DIGITACAO = 8000UL;    // 8s para desistir se parar de digitar no modo OFF

char senhaDigitada[5] = "";
int tamSenha = 0;

bool sistemaLigado = true;        // Começa ligado ao energizar (pode desligar com * + senha)
bool laserPronto = false;         // Só dispara depois que o laser bater no LDR pelo menos 1 vez
bool armando = false;             // Contagem de 10s de saída ao ligar
bool pedindoSenhaDesarme = false; // Usuário apertou '*' para desligar
bool contagemAtiva = false;       // Contagem de 10s após corte do laser
bool alarmeDisparado = false;
bool feixeEstavaCortado = false;

unsigned long tempoInicioContagem = 0;
unsigned long tempoInicioArmar = 0;
unsigned long tempoInicioDigitacao = 0;
int ultimoSegundo = 10;
int ultimoSegundoArmar = 10;

bool arLigado = false;
bool desligadoManual = false;
bool voltandoAoAmbiente = false;
int tempAtual = 25;
int tempSensor = 25;

unsigned long tempoAnteriorBuzzer = 0;
bool estadoSom = false;
unsigned long tempoAnteriorTemp = 0;
unsigned long tempoAnteriorSensores = 0;
unsigned long tempoAnteriorDHT = 0;
unsigned long tempoAnteriorSerial = 0;

bool atualizarLinha0 = true;
bool atualizarLinha1 = true;

// Módulo buzzer ativo em LOW: LOW = toca, HIGH = silêncio
void ligarBuzzer() {
  digitalWrite(Buzzer, LOW);
}

void desligarBuzzer() {
  digitalWrite(Buzzer, HIGH);
}

void setup() {
  Serial.begin(9600);

  pinMode(PinoLaser, OUTPUT);
  digitalWrite(PinoLaser, sistemaLigado ? HIGH : LOW); // Liga ou desliga conforme estado inicial

  digitalWrite(Buzzer, HIGH); // Já garante nível alto antes de virar saída
  pinMode(Buzzer, OUTPUT);
  desligarBuzzer();

  teclado.setDebounceTime(20); // Debounce para teclado físico real

  lcd.init();
  lcd.backlight();

  dht.begin();
  delay(1000); // Tempo para o DHT11 estabilizar ao ligar

  float leituraInicial = dht.readTemperature();
  if (!isnan(leituraInicial)) {
    tempSensor = round(leituraInicial);
  }
  tempAtual = tempSensor;
}

void loop() {
  // 1A. Lê o sensor do laser (A1) a cada 50ms
  if (millis() - tempoAnteriorSensores >= 50) {
    tempoAnteriorSensores = millis();

    int leituraLuz = analogRead(SensorPorta);
    bool feixeCortado = (leituraLuz < LIMITE_LUZ);

    if (sistemaLigado && !armando) {
      if (!laserPronto && !feixeCortado) {
        laserPronto = true;
        feixeEstavaCortado = false;
        Serial.println("Alarme armado (laser alinhado no LDR).");
      }

      if (laserPronto && feixeCortado && !feixeEstavaCortado && !contagemAtiva && !alarmeDisparado) {
        contagemAtiva = true;
        pedindoSenhaDesarme = false;
        tempoInicioContagem = millis();
        ultimoSegundo = 10;
        tamSenha = 0;
        senhaDigitada[0] = '\0';
        atualizarLinha1 = true;
        Serial.println("Laser cortado! Contagem de 10s iniciada...");
      }
    }
    feixeEstavaCortado = feixeCortado;

    // Mostra no Monitor Serial a cada 1s para calibrar o LDR com o laser
    if (millis() - tempoAnteriorSerial >= 1000) {
      tempoAnteriorSerial = millis();
      Serial.print("Luz(A1): ");
      Serial.print(leituraLuz);
      Serial.print(" | DHT11(A0): ");
      Serial.print(tempSensor);
      Serial.println(" C");
    }
  }

  // 1B. Contagem de saída de 10s ao apertar '*' para ligar o alarme
  if (armando) {
    unsigned long decorridoArmar = millis() - tempoInicioArmar;
    if (decorridoArmar >= TEMPO_SAIDA_ARMAR) {
      armando = false;
      sistemaLigado = true;
      laserPronto = false;            // Aguarda o feixe estar livre para começar a vigiar
      digitalWrite(PinoLaser, HIGH);  // Liga o laser junto com o alarme
      atualizarLinha1 = true;
      Serial.println("Tempo de saida encerrado! Alarme ON (laser ligado).");
    } else {
      int segArmar = 10 - (decorridoArmar / 1000);
      if (segArmar != ultimoSegundoArmar) {
        ultimoSegundoArmar = segArmar;
        atualizarLinha1 = true;
      }
    }
  }

  // 1C. Contagem regressiva de 10s após o corte do laser
  if (contagemAtiva) {
    unsigned long decorrido = millis() - tempoInicioContagem;
    if (decorrido >= TEMPO_ESPERA_ALARME) {
      contagemAtiva = false;
      alarmeDisparado = true;
      atualizarLinha1 = true;
      ligarBuzzer();
      estadoSom = true;
      tempoAnteriorBuzzer = millis();
      Serial.println("Tempo esgotado! Alarme disparado!");
    } else {
      int segundosRestantes = 10 - (decorrido / 1000);
      if (segundosRestantes != ultimoSegundo) {
        ultimoSegundo = segundosRestantes;
        atualizarLinha1 = true;
      }
    }
  }

  // 1D. Timeout caso aperte '*' para desligar e desista no meio
  if (pedindoSenhaDesarme && (millis() - tempoInicioDigitacao >= TIMEOUT_DIGITACAO)) {
    pedindoSenhaDesarme = false;
    tamSenha = 0;
    senhaDigitada[0] = '\0';
    atualizarLinha1 = true;
  }

  // 1E. Lê o DHT11 (A0) a cada 2000ms
  if (millis() - tempoAnteriorDHT >= 2000) {
    tempoAnteriorDHT = millis();

    float leituraTemp = dht.readTemperature();
    if (!isnan(leituraTemp)) {
      tempSensor = round(leituraTemp);
      bool tempAlta = (tempSensor >= TEMP_LIMITE);

      if (!tempAlta) {
        desligadoManual = false;
      }

      if (tempAlta && !arLigado && !desligadoManual) {
        arLigado = true;
        voltandoAoAmbiente = false;
        atualizarLinha0 = true;
      }
    }
  }

  // 2. Buzzer com bip curto (100ms ligado, 500ms desligado)
  if (alarmeDisparado) {
    unsigned long agora = millis();
    if (estadoSom && (agora - tempoAnteriorBuzzer >= 100)) {
      desligarBuzzer();
      estadoSom = false;
      tempoAnteriorBuzzer = agora;
    } else if (!estadoSom && (agora - tempoAnteriorBuzzer >= 500)) {
      ligarBuzzer();
      estadoSom = true;
      tempoAnteriorBuzzer = agora;
    }
  } else if (estadoSom) {
    desligarBuzzer();
    estadoSom = false;
  }

  // 3. Transição da Temperatura (250ms)
  if (arLigado) {
    if (millis() - tempoAnteriorTemp >= 250) {
      tempoAnteriorTemp = millis();
      if (tempAtual > TEMP_ALVO) {
        tempAtual--;
        atualizarLinha0 = true;
      }
    }
  } else {
    if (voltandoAoAmbiente) {
      if (millis() - tempoAnteriorTemp >= 250) {
        tempoAnteriorTemp = millis();
        if (tempAtual < tempSensor) {
          tempAtual++;
          atualizarLinha0 = true;
        } else {
          voltandoAoAmbiente = false;
        }
      }
    } else if (tempAtual != tempSensor) {
      tempAtual = tempSensor;
      atualizarLinha0 = true;
    }
  }

  // 4. Teclado 3x4
  char tecla = teclado.getKey();

  if (tecla) {
    if (tecla == '#') {
      arLigado = !arLigado;
      if (!arLigado) {
        desligadoManual = true;
        voltandoAoAmbiente = true;
      } else {
        desligadoManual = false;
        voltandoAoAmbiente = false;
      }
      atualizarLinha0 = true;
    }
    else if (tecla == '*') {
      if (!sistemaLigado && !armando) {
        // Alarme estava OFF -> ligar é livre, inicia contagem de saída de 10s
        armando = true;
        tempoInicioArmar = millis();
        ultimoSegundoArmar = 10;
        tamSenha = 0;
        senhaDigitada[0] = '\0';
        atualizarLinha1 = true;
        Serial.println("Ligando alarme... 10s para sair.");
      }
      else if (sistemaLigado) {
        // Alarme está ON (seguro, em contagem ou tocando) -> pede/reinicia digitação da senha
        if (!contagemAtiva && !alarmeDisparado) {
          pedindoSenhaDesarme = true;
          tempoInicioDigitacao = millis();
        }
        tamSenha = 0;
        senhaDigitada[0] = '\0';
        atualizarLinha1 = true;
      }
    }
    else if (tecla >= '0' && tecla <= '9') {
      // Só aceita dígitos se estiver pedindo senha para desligar, na contagem de 10s ou disparado
      if (pedindoSenhaDesarme || contagemAtiva || alarmeDisparado) {
        if (pedindoSenhaDesarme) {
          tempoInicioDigitacao = millis(); // Renova o tempo enquanto estiver digitando
        }

        if (tamSenha < 4) {
          senhaDigitada[tamSenha] = tecla;
          tamSenha++;
          senhaDigitada[tamSenha] = '\0';
          atualizarLinha1 = true;
        }

        if (tamSenha == 4) {
          // Se a tecla '2' do teclado continuar falhando, troque esta senha para ex: '1','3','4','5'
          if (senhaDigitada[0] == '1' && senhaDigitada[1] == '2' && senhaDigitada[2] == '3' && senhaDigitada[3] == '4') {
            sistemaLigado = false;
            laserPronto = false;
            armando = false;
            pedindoSenhaDesarme = false;
            contagemAtiva = false;
            alarmeDisparado = false;
            desligarBuzzer();
            digitalWrite(PinoLaser, LOW); // Desliga o laser junto com o alarme
            estadoSom = false;
            Serial.println("Senha correta! Alarme OFF (laser desligado).");
          }
          tamSenha = 0;
          senhaDigitada[0] = '\0';
          atualizarLinha1 = true;
        }
      }
    }
  }

  // 5. Atualiza só a linha do LCD que mudou
  if (atualizarLinha0) {
    lcd.setCursor(0, 0);
    if (!arLigado) {
      lcd.print("AR:OFF Temp:");
      lcd.print(tempAtual);
      lcd.print("C   ");
    } else if (tempAtual > TEMP_ALVO) {
      lcd.print("AR:ON ");
      lcd.print(tempAtual);
      lcd.print("C->");
      lcd.print(TEMP_ALVO);
      lcd.print("C   ");
    } else {
      lcd.print("AR:ON  ");
      lcd.print(tempAtual);
      lcd.print("C FIXO ");
    }
    atualizarLinha0 = false;
  }

  if (atualizarLinha1) {
    lcd.setCursor(0, 1);
    if (alarmeDisparado) {
      lcd.print("INVASAO! ");
      lcd.print(senhaDigitada);
      lcd.print("       ");
    } else if (contagemAtiva) {
      lcd.print("SENHA ");
      lcd.print(ultimoSegundo);
      lcd.print("s: ");
      lcd.print(senhaDigitada);
      lcd.print("     ");
    } else if (pedindoSenhaDesarme) {
      lcd.print("OFF Senha: ");
      lcd.print(senhaDigitada);
      lcd.print("     ");
    } else if (armando) {
      lcd.print("Armando: ");
      lcd.print(ultimoSegundoArmar);
      lcd.print("s     ");
    } else if (!sistemaLigado) {
      lcd.print("Alarme: OFF     ");
    } else {
      lcd.print("Alarme: Seguro  ");
    }
    atualizarLinha1 = false;
  }
}
