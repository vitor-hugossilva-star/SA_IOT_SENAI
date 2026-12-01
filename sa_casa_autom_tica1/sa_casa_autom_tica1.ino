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

char senhaDigitada[5] = "";
int tamSenha = 0;

bool alarmeArmado = false;
bool alarmeDisparado = false;
bool feixeEstavaCortado = false;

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

void setup() {
  Serial.begin(9600);

  pinMode(PinoLaser, OUTPUT);
  digitalWrite(PinoLaser, HIGH); // Liga o laser

  pinMode(Buzzer, OUTPUT);
  noTone(Buzzer);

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
  // 1A. Lê o sensor do laser (A1) a cada 50ms (pega cortes rápidos no feixe)
  if (millis() - tempoAnteriorSensores >= 50) {
    tempoAnteriorSensores = millis();

    int leituraLuz = analogRead(SensorPorta);
    if (!alarmeArmado && leituraLuz >= LIMITE_LUZ) {
      alarmeArmado = true;
    }

    bool feixeCortado = (leituraLuz < LIMITE_LUZ);
    if (alarmeArmado && feixeCortado && !feixeEstavaCortado) {
      alarmeDisparado = true;
      atualizarLinha1 = true;
      tone(Buzzer, 440); // Se achar baixo no buzzer real, mude 440 para 2000
      estadoSom = true;
      tempoAnteriorBuzzer = millis();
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

  // 1B. Lê o DHT11 (A0) a cada 2000ms (o DHT11 precisa desse intervalo mínimo)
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
      noTone(Buzzer);
      estadoSom = false;
      tempoAnteriorBuzzer = agora;
    } else if (!estadoSom && (agora - tempoAnteriorBuzzer >= 500)) {
      tone(Buzzer, 440); // Se achar baixo no buzzer real, mude 440 para 2000
      estadoSom = true;
      tempoAnteriorBuzzer = agora;
    }
  } else if (estadoSom) {
    noTone(Buzzer);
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
      tamSenha = 0;
      senhaDigitada[0] = '\0';
      atualizarLinha1 = true;
    }
    else if (tecla >= '0' && tecla <= '9') {
      if (tamSenha < 4) {
        senhaDigitada[tamSenha] = tecla;
        tamSenha++;
        senhaDigitada[tamSenha] = '\0';
        atualizarLinha1 = true;
      }

      if (tamSenha == 4) {
        // Se a tecla '2' do teclado continuar falhando, troque esta senha para ex: '1','3','4','5'
        if (senhaDigitada[0] == '1' && senhaDigitada[1] == '2' && senhaDigitada[2] == '3' && senhaDigitada[3] == '4') {
          alarmeDisparado = false;
          noTone(Buzzer);
          estadoSom = false;
        }
        tamSenha = 0;
        senhaDigitada[0] = '\0';
        atualizarLinha1 = true;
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
    } else {
      lcd.print("Alarme: Seguro  ");
    }
    atualizarLinha1 = false;
  }
}
