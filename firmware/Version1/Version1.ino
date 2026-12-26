//Pins
//Humidity Sensor
#define DHTPIN 4

//RTC Clock
#define RTCRST 5
#define RTCDAT 6
#define RTCCLK 7

//Nokia LCD
//sclk  = 12   /* clock       (display pin 7) */10K
//sdin  = 11   /* data-in     (display pin 6) */10K
//dc    = 10   /* data select (display pin 5) */10K
//reset = 9    /* reset       (display pin 4) */10K
//sce   = 8    /* enable      (display pin 3) */1K

#include <PCD8544.h>
#include <virtuabotixRTC.h>
#include "DHT.h"
#include <EEPROM.h>

//Temp sensor setup
DHT dht(DHTPIN, DHT11);

//RTC setup
virtuabotixRTC RTC(RTCCLK, RTCDAT, RTCRST);

//Display Details
static const byte LCD_WIDTH = 84;
static const byte LCD_HEIGHT = 48;
static const byte DEGREES_CHAR = 1;
static const byte degrees_glyph[] = { 0x00, 0x07, 0x05, 0x07, 0x00 };
static PCD8544 lcd;

//Change temp
#define maxtemp 50
#define mintemp 10
int inmode = 0;
int inmodetemp;
int temps[24];
int livehour = -1;
int livetemp = 0;
float tempinc;
int lastbutton = 0;


//functions
void getvals();//Gets temp vals from eeprom
void showtemp();//Reads temp and shows the temp in display
void showtime();//Shows the time in the display
void button();//Button functions

void setup() {
  getvals();
  Serial.begin(2000000);
  pinMode(A0, INPUT);
  lcd.begin(LCD_WIDTH, LCD_HEIGHT);
  lcd.createChar(1, degrees_glyph);
  dht.begin();
  Serial.println("Started");
}

void loop() {
  showtime();
  showtemp();
  button();
}

void button(){
  lcd.setCursor(0, 2);
  if (inmode < 10)
    lcd.print("0");
  lcd.print(inmode);
  lcd.print("H ");
  if (livetemp < 10)
    lcd.print("0");
  lcd.print(livetemp);
  lcd.print("\001C");

  int val = analogRead(A0);
  //    Serial.println(val);
  lcd.setCursor(0, 5);
  if (val < 60) {
    if (lastbutton == 1)
      return;
    lastbutton = 1;
    //    lcd.print ("Next___");
    inmode++;
    if (inmode >= 24) {
      inmode = 0;
    }
    livetemp = temps[inmode];
    Serial.print("Next ");
    Serial.print(inmode);
    Serial.print(" ");
    Serial.println(livetemp);
  }
  else if (val < 200) {
    if (lastbutton == 2)
      return;
    lastbutton = 2;
    //    lcd.print ("Prev___");
    inmode--;
    if (inmode <= -1) {
      inmode = 23;
    }
    livetemp = temps[inmode];
    //    Serial.print("Prev ");
    Serial.print(inmode);
    Serial.print(" ");
    Serial.println(livetemp);
  }
  else if (val < 450) {
    if (lastbutton == 3)
      return;
    lastbutton = 3;
    //    lcd.print ("Updated");
    temps[inmode] = livetemp;
    EEPROM.write(inmode, livetemp);
    Serial.print("Update ");
    Serial.print(inmode);
    Serial.print(" ");
    Serial.println(livetemp);
  }
  else if (val < 650) {
    if (lastbutton == 4)
      return;
    lastbutton = 4;
    //    lcd.print ("Val Up_");
    livetemp++;
    if (livetemp == (maxtemp + 1)) {
      livetemp = 0;
    } else if (livetemp == 1) {
      livetemp = mintemp;
    }
    //    Serial.print("Val up ");
    Serial.println(livetemp);
  }
  else if (val < 850) {
    if (lastbutton == 5)
      return;
    lastbutton = 5;
    //    lcd.print ("Val Low");
    livetemp--;
    if (livetemp == (mintemp - 1)) {
      livetemp = 0;
    } else if (livetemp == -1) {
      livetemp = maxtemp;
    }
    //    Serial.print("Val Low ");
    Serial.println(livetemp);
  } else {
    lastbutton = 0;
//    lcd.print ("_______");
  }
  if (lastbutton == 3)
    lcd.print ("Updated     ");
  else
    lcd.print ("By Mindiya K");
}

void showtime() {
  //Show time
  RTC.updateTime();
  lcd.setCursor(0, 0);
  if (RTC.month < 10)
    lcd.print('0');
  lcd.print(RTC.month);
  lcd.print("/");
  if (RTC.dayofmonth < 10)
    lcd.print('0');
  lcd.print(RTC.dayofmonth);
  lcd.print(" ");
  livehour = RTC.hours;
  if (livehour < 10)
    lcd.print('0');
  lcd.print(livehour);
  lcd.print(":");
  if (RTC.minutes < 10)
    lcd.print('0');
  lcd.print(RTC.minutes);
  lcd.print(":");
  if (RTC.seconds < 10)
    lcd.print('0');
  lcd.print(RTC.seconds);
}

void showtemp() {
  //Get temp
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  float f = dht.readTemperature(true);
  float hif = dht.computeHeatIndex(f, h);
  tempinc = dht.computeHeatIndex(t, h, false);
  if (isnan(h) || isnan(t) || isnan(f)) {
    Serial.println("Failed to read from DHT sensor!");
    //    return;
  }

  //Show temp
  else {
    lcd.setCursor(0, 1);
    lcd.print(tempinc, 1);
    lcd.print("\001C ");
    lcd.print(hif, 1);
    lcd.print("\001F ");
  }
}

void getvals() {
  for (int i = 0; i < 24; i++) {
    temps[i] = EEPROM.read(i);
    if (temps[i] < mintemp or temps[i] > maxtemp)
      temps[i] = 0;
  }
  Serial.println(temps[0]);
  livetemp = temps[0];
}
