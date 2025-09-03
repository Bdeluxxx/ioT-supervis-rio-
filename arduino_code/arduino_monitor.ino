#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <RTClib.h> 

LiquidCrystal_I2C lcd(0x27, 20, 4);

#define DHTPIN 5 
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

const int ledVermelho = 2;
const int ledAmarelo = 3; 
const int ledVerde = 4;

const char* diasSemana[] = {
  "Domingo", "Segunda-feira", "Terca-feira",
  "Quarta-feira", "Quinta-feira", "Sexta-feira", "Sabado"
};

RTC_DS3231 rtc;

unsigned long tempoAnteriorPagina = 0;
const long intervaloPagina = 2000;
int pagina = 0;

unsigned long tempoAnteriorLed = 0;
const long intervaloLed = 2000;
int estadoLed = 0;

void setup() {
  Serial.begin(9600);
  Wire.begin(); 
  
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Sistema Iniciado");
  
  if (!rtc.begin()) {
    lcd.setCursor(0, 1);
    lcd.print("Erro: RTC nao encontrado!");
    Serial.println("Erro ao encontrar o RTC!");
  }
  
  dht.begin();
  pinMode(ledVermelho, OUTPUT);
  pinMode(ledAmarelo, OUTPUT);
  pinMode(ledVerde, OUTPUT);
  lcd.clear();
}

void loop() {
  // Bloco para piscar os LEDs
  if (millis() - tempoAnteriorLed >= intervaloLed) {
    tempoAnteriorLed = millis();
    estadoLed++;
    if (estadoLed > 2) {
      estadoLed = 0;
    }

    digitalWrite(ledVermelho, LOW);
    digitalWrite(ledAmarelo, LOW);
    digitalWrite(ledVerde, LOW);
    
    if (estadoLed == 0) {
      digitalWrite(ledVermelho, HIGH);
    } else if (estadoLed == 1) {
      digitalWrite(ledAmarelo, HIGH);
    } else if (estadoLed == 2) {
      digitalWrite(ledVerde, HIGH);
    }
  }

  // Bloco de código para alternar as páginas do LCD
  if (millis() - tempoAnteriorPagina >= intervaloPagina) {
    tempoAnteriorPagina = millis();
    pagina++;
    if (pagina > 4) pagina = 0;
    lcd.clear();
    
    DateTime now;
    if (!rtc.begin()) {
      Serial.println("Erro ao encontrar o RTC!");
    } else {
      now = rtc.now();
    }

    switch (pagina) {
      case 0:
      {
        float h = dht.readHumidity();
        float t = dht.readTemperature();
        
        lcd.setCursor(0, 0);
        if (isnan(h) || isnan(t)) {
          lcd.print("Erro no sensor!");
        } else {
          float t_corrigida = t - 4.0; 
          lcd.print("Temp: ");
          lcd.print(t_corrigida, 1);
          lcd.print((char)223);
          lcd.print("C");
          
          lcd.setCursor(0, 1);
          lcd.print("Umid: ");
          lcd.print(h, 1);
          lcd.print("%");
        }
      }
      break;
      case 1:
        lcd.setCursor(0, 0);
        lcd.print("Dia da Semana:");
        if (rtc.begin()) {
            lcd.setCursor(0, 1);
            lcd.print(diasSemana[now.dayOfTheWeek()]);
        } else {
            lcd.setCursor(0, 1);
            lcd.print("RTC Desconectado!");
        }
        break;
      case 2:
        lcd.setCursor(0, 0);
        lcd.print(" DEUS ACIMA DE TUDO ");
        lcd.setCursor(0, 1);
        lcd.print(" ARRASTA PRA CIMA !");
        break;
      case 3:
        if (rtc.begin()) {
            lcd.setCursor(0, 0);
            lcd.print("Hora: ");
            if (now.hour() < 10) lcd.print("0"); lcd.print(now.hour());
            lcd.print(":");
            if (now.minute() < 10) lcd.print("0"); lcd.print(now.minute());
            lcd.print(":");
            if (now.second() < 10) lcd.print("0"); lcd.print(now.second());
            
            lcd.setCursor(0, 1);
            lcd.print("Data: ");
            if (now.day() < 10) lcd.print("0"); lcd.print(now.day());
            lcd.print("/");
            if (now.month() < 10) lcd.print("0"); lcd.print(now.month());
            lcd.print("/");
            lcd.print(now.year());
        } else {
            lcd.setCursor(0, 0);
            lcd.print("RTC Desconectado!");
        }
        break;
      case 4:
        lcd.setCursor(0, 0);
        lcd.print("   GURIZADA   ");
        lcd.setCursor(0, 1);
        lcd.print("     DA     ");
        lcd.setCursor(0, 2);
        lcd.print("   ROBOTICA!    ");
        break;
    }
  }
}