#define TRIAC 2//Triac pin
#define ZEROCROSSINGPIN 3//zero crossing circuit pin

bool counter = 0;
unsigned long prevtime = 0;
unsigned long prevtime2 = 0;
int speed = 20;//10 - 40

void zero_crossing_orig() {
  prevtime2 = millis();
  if (speed > 30 and speed < 10) {
    Serial.println(speed);
    return;
  }
  int choptime = 200 * speed;
  Serial.print(millis()-prevtime2);
  Serial.print("   ");
  Serial.print(choptime / 1000);
  Serial.print("   ");
  Serial.println(speed);
  delayMicroseconds(choptime);
  digitalWrite(TRIAC, HIGH);
  delayMicroseconds(500);
  digitalWrite(TRIAC, LOW);
  
//  if (counter == 0) {
//    int hertz = 1000/(millis() - prevtime);
////    unsigned long q = ((unsigned long)ampVolt) / 10000;
////    unsigned long r = ((unsigned long) ampVolt) % 10000;
////    Serial.print(q, DEC);  //prints: 2
////    Serial.print('.');    //prints: 2.
////    Serial.println(r, DEC); //prints: 2.4576  (4-digit precision)
//    //    if(prevtime != 0 and (hertz > 51 or hertz < 49)){
//    //      Serial.println("Error");
//    //    }
//    Serial.print(hertz);
//    Serial.print("  ");
//    Serial.println(millis() - prevtime);
//    prevtime = millis();
//    counter = 1;
//  }else
//    counter = 0;
}

void zero_crossing() {
  Serial.print(counter);
  Serial.print(" ");
  Serial.print(counter <= speed);
  Serial.print(" ");
  Serial.println(speed);
  if (counter < speed and speed > 0) {
    digitalWrite(TRIAC, HIGH);
    delayMicroseconds(3000);
    digitalWrite(TRIAC, LOW);
  }
  counter ++;
  if (counter == 3)
    counter = 0;
}

void setup() {
  Serial.begin(2000000);
  pinMode (TRIAC, OUTPUT);
  digitalWrite(TRIAC, LOW);
//  pinMode (A0, INPUT);
  attachInterrupt(digitalPinToInterrupt(ZEROCROSSINGPIN), zero_crossing_orig, CHANGE);
  //  attachInterrupt(digitalPinToInterrupt(ZEROCROSSINGPIN), zero_crossing, CHANGE);
  Serial.println("Started");
}

void loop() {
//  speed = map(analogRead(A0), 0, 1023, 10, 40);//zero_crossing_orig
  //  speed = map(analogRead(A0), 0, 1023, -1, 4) * 1;//zero_crossing
}
