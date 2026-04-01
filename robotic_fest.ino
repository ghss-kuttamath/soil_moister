#include <LiquidCrystal_I2C.h>
#include <Wire.h>

#define soil_pin 34
#define motor 13

LiquidCrystal_I2C lcd(0x27,16,2);

void setup() {
  Serial.begin(115200);
  pinMode(motor, OUTPUT);  
  pinMode(soil_pin,INPUT);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);

}

void loop() {
  int soil_value = analogRead(soil_pin);
  int percent = map(soil_value, 3000, 1200, 0, 100);
  Serial.println(percent);
  

  if (soil_value > 2500) {
    digitalWrite(motor, HIGH);
  } else {
    digitalWrite(motor, LOW);
  }
  lcd.setCursor(0,1);
  lcd.print(soil_value);
  if (soil_value < 1365) {
    lcd.setCursor(0, 0);   
       lcd.print("HIGH    ");
  } else if (soil_value > 1365 && soil_value <2730) {
    lcd.setCursor(0, 0);
    lcd.print("MEDIUM    ");
  } else {
    lcd.setCursor(0, 0);
     lcd.print("LOW      ");
  }
  delay(100);
}

