#include <PCD8544.h>
#include <virtuabotixRTC.h>
#include "DHT.h"

//Temp sensor setup
DHT dht(4, DHT11);

//RTC setup
virtuabotixRTC RTC(7, 6, 5);

// Display Details
static const byte LCD_WIDTH = 84;
static const byte LCD_HEIGHT = 48;
static const byte DEGREES_CHAR = 1;
static const byte degrees_glyph[] = { 0x00, 0x07, 0x05, 0x07, 0x00 };
static PCD8544 lcd;

void setup() {
  lcd.begin(84, 48);
  lcd.createChar(1, degrees_glyph);
  dht.begin();
}

void loop() {
  //Show time
  RTC.updateTime();
  lcd.setCursor(0, 0);
  lcd.print(RTC.month);
  lcd.print("/");
  lcd.print(RTC.dayofmonth);
  lcd.print(" ");
  lcd.print(RTC.hours);
  lcd.print(":");
  lcd.print(RTC.minutes);
  lcd.print(":");
  lcd.print(RTC.seconds);


  //Get temp
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  float f = dht.readTemperature(true);
  float hif = dht.computeHeatIndex(f, h);
  float hic = dht.computeHeatIndex(t, h, false);
  if (isnan(h) || isnan(t) || isnan(f)) {
    Serial.println(F("Failed to read from DHT sensor!"));
    return;
  }

  //Show temp
  lcd.setCursor(0, 1);
  lcd.print(hic, 1);
  lcd.print("\001C ");
  lcd.print(hif, 1);
  lcd.print("\001F ");
}
