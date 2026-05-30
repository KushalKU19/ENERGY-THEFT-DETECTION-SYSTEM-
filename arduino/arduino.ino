#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Sensors
int acsInput = A0;
int acsOutput = A1;

// Outputs
int buzzer = 8;
int greenLED = 6;
int redLED = 7;

// Sensitivity (adjust if needed)
float threshold = 0.2;

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();
 
  pinMode(buzzer, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  lcd.setCursor(0,0);
  lcd.print("Energy Monitor");
  lcd.setCursor(0,1);
  lcd.print("initializing...");
  delay(2000);
  lcd.clear();
}

// Stable ACS reading (noise reduced)
float readCurrent(int pin) {

  long sum = 0;

  for (int i = 0; i < 50; i++) {
    sum += analogRead(pin);
    delayMicroseconds(200);
  }

  float value = sum / 50.0;

  float voltage = value * (5.0 / 1023.0);

  float current = (voltage - 2.5) / 0.185;

  return abs(current);
}

void loop() {

  // IMPORTANT: correct mapping
  float I1 = readCurrent(acsInput);   // Input current
  float I2 = readCurrent(acsOutput);  // Output current

  float diff = abs(I1 - I2);
  Serial.print(I1);
  Serial.print(",");
  Serial.print(I2);
  Serial.print(",");
  Serial.println(diff);

  Serial.print("I1: "); Serial.print(I1);
  Serial.print(" I2: "); Serial.print(I2);
  Serial.print(" Diff: "); Serial.println(diff);

  lcd.clear();

  // NORMAL condition
  if (diff < threshold) {

    digitalWrite(buzzer, HIGH);
    digitalWrite(redLED, LOW);
    digitalWrite(greenLED, HIGH);

    lcd.setCursor(0,0);
    lcd.print("THEFT DETECTED");
    lcd.setCursor(0,1);
    lcd.print("ALERT");

  } 
  // THEFT condition
  else {

    digitalWrite(buzzer, LOW);
    digitalWrite(redLED, HIGH);
    digitalWrite(greenLED, LOW);

    lcd.setCursor(0,0);
    lcd.print("normal");
    lcd.setCursor(0,1);
    lcd.print("power safe");
  }

  delay(1000);
}