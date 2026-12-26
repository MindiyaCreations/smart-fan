int hour, temp;

void setup() {
  Serial.begin(9600);
}

void loop() {
  if (Serial.available() > 0) {
    // read the incoming byte:
    int val = Serial.read();
      Serial.print("val ");
      Serial.println(val, DEC);
    if (val >= 32 && val <= 55) {
      hour = val - 32;
    }if (val >= 60 && val <= 100) {
      temp = val - 50;
      Serial.print(hour, DEC);
      Serial.print("  ");
      Serial.println(temp, DEC);
    }
  }
}
