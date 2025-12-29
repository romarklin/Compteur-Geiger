#include <Wire.h>
#include <LiquidCrystal_I2C.h>

volatile int count = 0;
int cpm = 0;
int oldminute = 0;
int oldcount = 0;
volatile long beepstart = 0;
volatile boolean flagup = 0;

LiquidCrystal_I2C lcd(0x27, 16, 2); // Initialisez l'écran LCD avec l'adresse I2C et les dimensions (16 colonnes, 2 lignes)

void setup() {
  pinMode(2, INPUT); // Défini comme pin d'entrée du signal
  pinMode(4, OUTPUT); // Définissez le pin 4 comme sortie pour la LED
  pinMode(7, OUTPUT); // Définissez le pin 5 comme sortie pour le buzzer
  lcd.init(); // Initialisez l'écran LCD
  lcd.backlight(); // Activez le rétroéclairage de l'écran LCD
  attachInterrupt(digitalPinToInterrupt(2), pulse, CHANGE); // Utilisez une autre broche pour l'interruption
  Serial.begin(9600);
  Serial.println("debut");
}

void loop() {
  int minute = millis() / 60000;
  if (millis() - beepstart > 2) {
    digitalWrite(13, 0);
    beepstart = 0;
  }
  if (flagup){
    Serial.println(count);
    flagup=0;
  }

  if (minute > oldminute) {
    cpm = count - oldcount;
    lcd.setCursor(0, 0);
    lcd.print(cpm);
    lcd.print(" count/min");
    oldcount = count;
    oldminute = minute;
  }
  lcd.setCursor(0, 1); // Déplacer le curseur à la deuxième ligne
  lcd.print("Count: ");
  lcd.print(count);
}

void pulse() {
  if (digitalRead(2)){
    count++;
    digitalWrite(4, HIGH); // Allumez la LED brièvement
    //tone(7, 1000, 50); // Activez le buzzer à une fréquence donnée pendant 50 millisecondes
    delay(50); // Attendez un court instant (50 millisecondes dans cet exemple)
    digitalWrite(4, LOW); // Éteignez la LED
    digitalWrite(7,HIGH);
    delay(10);
    digitalWrite(7,LOW);
    flagup = 1;
    beepstart = millis();
  }
}
