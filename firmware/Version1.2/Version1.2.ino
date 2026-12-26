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

#define TRIAC 2//Triac pin
#define ZEROCROSSINGPIN 3//zero crossing circuit pin

#define Button A0
//EO Pins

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
static PCD8544 lcd(12, 11, 10, 9, 8);

//Change temp
#define maxtemp 50
#define mintemp 10
int inmode = 0;
int inmodetemp;
int temps[24];
int livehour = -1;
int livetemp = 0;
float tempinc;
float t;
int lastbutton = 0;
unsigned long prevtime = 0;
int error;
int speed;
bool runac = false;
long last_measured_time = 0;
int hour_bluetooth = 0, temp_bluetooth = mintemp;

//functions
void getvals();//Gets temp vals from eeprom
void showtemp();//Reads temp and shows the temp in display
void showtime();//Shows the time in the display
void button();//Button functions
void zero_crossing();//Speed Contorller

void setup() {
  getvals();
  Serial.begin(9600);
  pinMode(Button, INPUT);
  pinMode (TRIAC, OUTPUT);
  digitalWrite(TRIAC, LOW);
  lcd.begin(LCD_WIDTH, LCD_HEIGHT);
  lcd.createChar(1, degrees_glyph);
  dht.begin();
  attachInterrupt(digitalPinToInterrupt(ZEROCROSSINGPIN), zero_crossing, CHANGE);
  Serial.println("Started");
}

void loop() {
  showtime();
  bluetooth();

  if (millis() - last_measured_time > 3000) {
    showtemp();
    last_measured_time = millis();
  }
  button();

  if (runac) {
    lcd.setCursor(0, 3);
    if (temps[livehour] < 10)
      lcd.print('0');
    lcd.print(temps[livehour]);
    lcd.print("\001C ");
    if (error < 10)
      lcd.print('0');
    lcd.print(error);
    lcd.print("\001C ");
    if (speed < 10)
      lcd.print('0');
    lcd.print(speed);
  }
  else {
    lcd.setCursor(0, 3);
    lcd.print("              ");
  }
}

void bluetooth() {
  if (Serial.available() > 0) {
    int val = Serial.read();
    if (val >= 32 && val <= 55) {
      hour_bluetooth = val - 32;
    } if (val >= 60 && val <= (maxtemp - mintemp) + 60) {
      temp_bluetooth = val - 60 + mintemp;
      Serial.print("Blutooth change ");
      Serial.print(hour_bluetooth, DEC);
      Serial.print("  ");
      Serial.println(temp_bluetooth, DEC);
      temps[hour_bluetooth] = temp_bluetooth;
      EEPROM.write(hour_bluetooth, temp_bluetooth);
      if (inmode == hour_bluetooth) {
        livetemp = temps[inmode];
        lcd.setCursor(0, 2);
        if (inmode < 10)
          lcd.print("0");
        lcd.print(inmode);
        lcd.print("H ");
        if (livetemp < 10)
          lcd.print("0");
        lcd.print(livetemp);
        lcd.print("\001C");
      }
    }
  }
}

void zero_crossing() {
  int desired = temps[livehour];
  if (desired == 0 or tempinc < 5 or isnan(tempinc)) {
    //    lcd.setCursor(0, 3);
    //    lcd.print("              ");
    runac = false;
    return;
  }
  error = tempinc - desired;
  if (error < 0) {
    runac = false;
    //    lcd.setCursor(0, 3);
    //    lcd.print("              ");
    return;
  }
  //  Serial.print(error);
  //  Serial.print("    ");
  //  Serial.print(map(error, 0, tempinc - mintemp, 27, 10));
  //  Serial.print("    ");
  speed = map(error, 0, tempinc - mintemp, 27, 10);
  if (speed > 27 or speed < 10) {
    //    Serial.println(speed);
    runac = false;
    return;
  }
  runac = true;
  int choptime = 200 * speed;
  //  Serial.print(error);
  //  Serial.print("   ");
  //  Serial.print(millis() - prevtime);
  //  Serial.print("   ");
  //  Serial.print(choptime / 1000);
  //  Serial.print("   ");
  //  Serial.println(speed);
  delayMicroseconds(choptime);
  digitalWrite(TRIAC, HIGH);
  delayMicroseconds(500);
  digitalWrite(TRIAC, LOW);
  prevtime = millis();
}

void button() {
  lcd.setCursor(0, 2);
  if (inmode < 10)
    lcd.print("0");
  lcd.print(inmode);
  lcd.print("H ");
  if (livetemp < 10)
    lcd.print("0");
  lcd.print(livetemp);
  lcd.print("\001C");
//  lcd.print(" ");
//  lcd.print(t,1);

  int val = analogRead(Button);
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
  t = dht.readTemperature();
  float f = dht.readTemperature(true);
  float hif = dht.computeHeatIndex(f, h);
  tempinc = dht.computeHeatIndex(t, h, false);
float heatindex = -42.379 + 2.04901523 * t + 10.14333127 * h +
         -0.22475541 * t * h +
         -0.00683783 * pow(t, 2) +
         -0.05481717 * pow(h, 2) +
         0.00122874 * pow(t, 2) * h +
         0.00085282 * t * pow(h, 2) +
         -0.00000199 * pow(t, 2) * pow(h, 2);
  if (isnan(h) || isnan(t) || isnan(f)) {
    Serial.println("Failed to read from DHT sensor!");
    lcd.setCursor(0, 1);
    lcd.print("Sensor Error ");
    tempinc = -1;
    //    return;
  }

  //Show temp
  else {
    lcd.setCursor(0, 1);
    lcd.print(tempinc, 1);
    lcd.print("\001C ");
//    lcd.print(heatind, 1);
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
