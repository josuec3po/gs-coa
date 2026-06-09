#include <Adafruit_LiquidCrystal.h>

// Inicializa LCD 
Adafruit_LiquidCrystal lcd(0);

// Definição dos pinos 
const int PIN_TEMP = A0;
const int PIN_LDR  = A1;
const int PIN_VIBRACAO = 2;
const int PIN_LED_ALERTA = 12;
const int PIN_BUZZER = 13;

const float LIMITE_TEMP_MAX = 45.0; 

void setup() {
  pinMode(PIN_VIBRACAO, INPUT);
  pinMode(PIN_LED_ALERTA, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  
  // Inicia Adafruit
  lcd.begin(16, 2);
  lcd.setBacklight(1); // Liga a luz de fundo do LCD
  
  // Tela inicio
  lcd.setCursor(0, 0);
  lcd.print("  CAPSULA IOT  ");
  lcd.setCursor(0, 1);
  lcd.print("  INICIANDO...  ");
  delay(1500);
  lcd.clear();
}

void loop() {
  // Sensor dr temperatura 
  int leituraTemp = analogRead(PIN_TEMP);
  float tensao = leituraTemp * (5.0 / 1023.0); 
  float temperatura = (tensao - 0.5) * 100.0;

  // Leitura da luminosidade
  int leituraLuz = analogRead(PIN_LDR);
  int porcentagemLuz = map(leituraLuz, 0, 1023, 0, 100);

  // Leitura do sensor de vibração 
  bool impactoDetectado = digitalRead(PIN_VIBRACAO);

  // Lógica de Perigo
  bool perigoSurgido = (temperatura > LIMITE_TEMP_MAX) || (impactoDetectado == HIGH);

  if (perigoSurgido) {
    // ALERTA:
    digitalWrite(PIN_LED_ALERTA, HIGH); 
    tone(PIN_BUZZER, 330); // Dispara o buzzer
    
    lcd.setCursor(0, 0);
    lcd.print("! ALERTA CRITICO !");
    lcd.setCursor(0, 1);
    if (temperatura > LIMITE_TEMP_MAX) {
      lcd.print("SUPERAQUECIMENTO ");
    } else {
      lcd.print("TURBULENCIA ");
    }
  } 
  else {
    // SINALIZAÇÃO NORMAL:
    digitalWrite(PIN_LED_ALERTA, LOW);  // Desliga o LED
    noTone(PIN_BUZZER);                 // Desliga o buzzer

    // Mostra os dados em tempo real no LCD
    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(temperatura, 1);
    lcd.print(" C   ");

    lcd.setCursor(0, 1);
    lcd.print("Luz: ");
    lcd.print(porcentagemLuz);
    lcd.print("%  Vib:OK  ");
  }
  
  delay(250); // Atualização constante 
}
