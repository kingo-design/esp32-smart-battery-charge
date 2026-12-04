// ESP32 smart battery charger - battery monitor
// Reads the battery voltage (through a 2 x 100 kOhm divider) and shows it on a 16x2 I2C LCD.
// The TP4056 module does the charging by itself.

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD 16x2 with I2C (address 0x27, try 0x3F if the screen stays blank)
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int batteryPin = 34;      // G34: middle of the 2 resistors
float correction = 1.0;         // change this if the voltage is not exact

void setup() {
  Wire.begin(26, 27);           // SDA = G26, SCL = G27
  lcd.init();                   // start the LCD
  lcd.backlight();              // turn on the light
  lcd.setCursor(0, 0);
  lcd.print("Battery charger");
  delay(1500);
  lcd.clear();
}

void loop() {
  // 1) Read the pin 10 times and make the average
  long total = 0;
  for (int i = 0; i < 10; i++) {
    total = total + analogReadMilliVolts(batteryPin);
    delay(5);
  }
  float pinMillivolts = total / 10.0;

  // 2) The divider cuts the voltage in half, so we multiply by 2
  float batteryVolts = (pinMillivolts / 1000.0) * 2.0 * correction;

  // 3) Percentage: 3.0 V = 0 %, 4.2 V = 100 %
  int percent = (batteryVolts - 3.0) / (4.2 - 3.0) * 100;
  if (percent < 0) percent = 0;
  if (percent > 100) percent = 100;

  // 4) Show on the LCD
  lcd.setCursor(0, 0);
  lcd.print("Voltage: ");
  lcd.print(batteryVolts, 2);
  lcd.print(" V ");

  lcd.setCursor(0, 1);
  lcd.print("Battery: ");
  lcd.print(percent);
  lcd.print(" %   ");

  delay(1000);                  // update every 1 second
}
