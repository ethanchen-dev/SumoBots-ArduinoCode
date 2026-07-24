#include <Arduino.h>

/*******************************************
 * 1. MOTOR PIN DEFINITIONS
 *******************************************/

// Right motor: L298N channel A
const byte RIGHT_SPEED = 9;  // ENA
const byte RIGHT_F = A0;     // IN1
const byte RIGHT_R = A1;     // IN2

// Left motor: L298N channel B
const byte LEFT_SPEED = 10;  // ENB
const byte LEFT_F = A2;      // IN3
const byte LEFT_R = A3;      // IN4

// Start slowly while testing.
const byte DRIVE_SPEED = 150;


/*******************************************
 * 2. IR SENSOR PIN DEFINITIONS — NEW
 *******************************************/

const byte LEFT_IR = 2;
const byte RIGHT_IR = 3;

// Change this to HIGH if your sensors produce HIGH on white.
const byte EDGE_STATE = LOW;


/*******************************************
 * 3. SETUP
 *******************************************/

void setup() {
  Serial.begin(9600);

  // Configure motor pins.
  pinMode(RIGHT_SPEED, OUTPUT);
  pinMode(RIGHT_F, OUTPUT);
  pinMode(RIGHT_R, OUTPUT);

  pinMode(LEFT_SPEED, OUTPUT);
  pinMode(LEFT_F, OUTPUT);
  pinMode(LEFT_R, OUTPUT);

  // Configure IR sensor pins — NEW.
  pinMode(LEFT_IR, INPUT);
  pinMode(RIGHT_IR, INPUT);

  motorSTOP();

  Serial.println("Waiting 5 seconds before starting...");
  delay(5000);
  Serial.println("Starting!");
}


/*******************************************
 * 4. MAIN BEHAVIOUR — CHANGED
 *******************************************/

void loop() {
  bool leftEdge = leftEdgeDetected();
  bool rightEdge = rightEdgeDetected();

  // Print readings for testing.
  Serial.print("Left edge: ");
  Serial.print(leftEdge);

  Serial.print("  Right edge: ");
  Serial.println(rightEdge);

  // Boundary detection has highest priority.
  if (leftEdge || rightEdge) {
    escapeEdge(leftEdge, rightEdge);
  } else {
    // No boundary detected, so rotate and search.
    turnRight();
  }

  delay(10);
}


/*******************************************
 * 5. SENSOR FUNCTIONS — NEW
 *******************************************/

bool leftEdgeDetected() {
  return digitalRead(LEFT_IR) == EDGE_STATE;
}

bool rightEdgeDetected() {
  return digitalRead(RIGHT_IR) == EDGE_STATE;
}


/*******************************************
 * 6. MOTOR CONTROL FUNCTIONS
 *******************************************/

void setMotorSpeeds(byte rightSpeed, byte leftSpeed) {
  analogWrite(RIGHT_SPEED, rightSpeed);
  analogWrite(LEFT_SPEED, leftSpeed);
}

void motorSTOP() {
  // Reset PWM as well as direction pins — CHANGED.
  analogWrite(RIGHT_SPEED, 0);
  analogWrite(LEFT_SPEED, 0);

  digitalWrite(RIGHT_F, LOW);
  digitalWrite(RIGHT_R, LOW);

  digitalWrite(LEFT_F, LOW);
  digitalWrite(LEFT_R, LOW);
}

void driveForward() {
  digitalWrite(RIGHT_F, HIGH);
  digitalWrite(RIGHT_R, LOW);

  digitalWrite(LEFT_F, HIGH);
  digitalWrite(LEFT_R, LOW);

  setMotorSpeeds(DRIVE_SPEED, DRIVE_SPEED);
}

void driveBackward() {
  digitalWrite(RIGHT_F, LOW);
  digitalWrite(RIGHT_R, HIGH);

  digitalWrite(LEFT_F, LOW);
  digitalWrite(LEFT_R, HIGH);

  setMotorSpeeds(DRIVE_SPEED, DRIVE_SPEED);
}

void turnRight() {
  digitalWrite(RIGHT_F, LOW);
  digitalWrite(RIGHT_R, HIGH);

  digitalWrite(LEFT_F, HIGH);
  digitalWrite(LEFT_R, LOW);

  setMotorSpeeds(DRIVE_SPEED, DRIVE_SPEED);
}

void turnLeft() {
  digitalWrite(RIGHT_F, HIGH);
  digitalWrite(RIGHT_R, LOW);

  digitalWrite(LEFT_F, LOW);
  digitalWrite(LEFT_R, HIGH);

  setMotorSpeeds(DRIVE_SPEED, DRIVE_SPEED);
}


/*******************************************
 * 7. EDGE ESCAPE BEHAVIOUR — NEW
 *******************************************/

void escapeEdge(bool leftEdge, bool rightEdge) {
  motorSTOP();
  delay(50);

  // Move away from the boundary.
  driveBackward();
  delay(300);

  // Turn away from whichever sensor detected the edge.
  if (leftEdge && !rightEdge) {
    turnRight();
  } else if (rightEdge && !leftEdge) {
    turnLeft();
  } else {
    // Both sensors detected the boundary.
    turnRight();
  }

  delay(300);
  motorSTOP();
}