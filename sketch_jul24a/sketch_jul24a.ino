#include <Arduino.h>

const byte LEFT_IR = 2;
const byte RIGHT_IR = 3;

void setup() {
  Serial.begin(9600);

  pinMode(LEFT_IR, INPUT);
  pinMode(RIGHT_IR, INPUT);

  Serial.println("IR sensor test started");
  Serial.println("Move black and white surfaces under each sensor.");
}

void loop() {
  testIRSensors();
  delay(250);
}

void testIRSensors() {
  int leftReading = digitalRead(LEFT_IR);
  int rightReading = digitalRead(RIGHT_IR);

  Serial.print("Left: ");
  Serial.print(leftReading);

  Serial.print("    Right: ");
  Serial.println(rightReading);
}