#include <LiquidCrystal.h>
#include <math.h>

// LCD pins: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const int analogPin = A0;

// Divider values
const float R_FIXED = 10000.0;   // 10k resistor to GND
const float BETA    = 3950.0;    // typical 10k NTC
const float T0      = 298.15;    // 25°C in Kelvin
const float R0      = 10000.0;   // 10k at 25°C

void setup() {
  lcd.begin(16, 2);
  lcd.clear();
}

void loop() {
  int raw = analogRead(analogPin);

  // Convert raw ADC to voltage
  float v = raw * (5.0 / 1023.0);

  // Compute thermistor resistance
  float rTherm = R_FIXED * ((5.0 / v) - 1.0);

  // Beta equation
  float invT = (1.0 / T0) + (1.0 / BETA) * log(rTherm / R0);
  float tempK = 1.0 / invT;
  float tempC = tempK - 273.15;

  // Display
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(tempC, 1);
  lcd.print(" C   ");

  lcd.setCursor(0, 1);
  lcd.print("Raw: ");
  lcd.print(raw);
  lcd.print("    ");

  delay(300);
}
