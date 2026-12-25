void setup() {
  for (int i = 2; i <= 9; i++) {
    pinMode(i, OUTPUT);
  }
}

void loop() {
  int sensorValue = analogRead(A0);

  char number = map(sensorValue, 0, 1023, 0, 127);

  displayBinary(number);

}

void displayBinary(int number) {
  for (int i = 2; i <= 9; i++) {
    int bitValue = bitRead(number, i - 2); 
    digitalWrite(i, bitValue); 
  }
}