// Read-only bench extraction of the original V2.0 instrument interfaces.
// This build contains only the sensor acquisition and display path.
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_ADS1X15.h>
#include <max6675.h>
#include <U8g2lib.h>

constexpr int WATER_LEVEL_PIN = 2;
constexpr int THERMO_SO_PIN = 5;
constexpr int THERMO_CS_PIN = 6;
constexpr int THERMO_SCK_PIN = 7;
constexpr int I2C_SDA_PIN = 8;
constexpr int I2C_SCL_PIN = 9;

Adafruit_ADS1115 adc;
MAX6675 thermocouple(THERMO_SCK_PIN, THERMO_CS_PIN, THERMO_SO_PIN);
U8G2_SH1106_128X64_NONAME_F_HW_I2C display(U8G2_R0, U8X8_PIN_NONE);
bool adcReady;

void setup() {
  Serial.begin(115200);
  pinMode(WATER_LEVEL_PIN, INPUT);
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  display.begin();
  adcReady = adc.begin();
  Serial.println("Instrumentation bench display");
}

void loop() {
  const double temperature = thermocouple.readCelsius();
  const int waterInput = digitalRead(WATER_LEVEL_PIN);
  char temperatureLine[32], pressureLine[32], waterLine[24];
  snprintf(temperatureLine, sizeof temperatureLine, "Temp %.1f C", temperature);
  if (adcReady) {
    const int16_t pressureRaw = adc.readADC_SingleEnded(0);
    snprintf(pressureLine, sizeof pressureLine, "ADC A0 raw %d", pressureRaw);
  } else {
    snprintf(pressureLine, sizeof pressureLine, "ADC unavailable");
  }
  snprintf(waterLine, sizeof waterLine, "Water input %d", waterInput);
  display.clearBuffer();
  display.setFont(u8g2_font_6x10_tf);
  display.drawStr(0, 12, "BENCH INSTRUMENTATION");
  display.drawStr(0, 29, temperatureLine);
  display.drawStr(0, 45, pressureLine);
  display.drawStr(0, 61, waterLine);
  display.sendBuffer();
  Serial.printf("%s | %s | %s\n", temperatureLine, pressureLine, waterLine);
  delay(1000);
}
