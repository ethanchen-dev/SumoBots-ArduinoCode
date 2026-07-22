// --- Ultrasonic Sensor Pins ---
const int trigPin = 9;
const int echoPin = 10;

// --- Motor A (Left Motor) Pins ---
const int motorADir = 4;   // Direction pin
const int motorASpeed = 5; // PWM pin for speed (must be a PWM pin: 3, 5, 6, 9, 10, or 11)

// --- Motor B (Right Motor) Pins ---
const int motorBDir = 7;   // Direction pin
const int motorBSpeed = 6; // PWM pin for speed

// --- Variables & Thresholds ---
const int detectionThreshold = 40; // Distance in cm to trigger attack
const int searchSpeed = 150;       // Speed for spinning/searching (0-255)
const int attackSpeed = 255;       // Full speed for pushing (0-255)

void setup() {
  // Initialize Serial Monitor for debugging
  Serial.begin(9600);

  // Set sensor pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Set motor pins
  pinMode(motorADir, OUTPUT);
  pinMode(motorASpeed, OUTPUT);
  pinMode(motorBDir, OUTPUT);
  pinMode(motorBSpeed, OUTPUT);

  // Brief delay before the match starts (Safety requirement in most rules)
  delay(3000); 
}

void loop() {
  int distance = getDistance();
  Serial.print("Distance: ");
  Serial.println(distance);

  // Basic AI Logic
  if (distance > 0 && distance < detectionThreshold) {
    // Opponent detected!
    attack();
  } else {
    // No opponent seen, keep searching
    search();
  }
  
  delay(50); // Small delay to stabilize sensor readings
}

// --- Helper Functions ---

// Function to read distance from the HC-SR04
int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  long duration = pulseIn(echoPin, HIGH);
  int distanceCm = duration * 0.034 / 2; // Speed of sound wave divided by 2 (go and back)
  
  // Handle out-of-bounds readings
  if (distanceCm > 400 || distanceCm <= 0) {
    return 999; 
  }
  return distanceCm;
}

// Function to spin in place to find the opponent
void search() {
  // Turn Left Motor Forward, Right Motor Backward (or vice versa)
  digitalWrite(motorADir, HIGH);
  digitalWrite(motorBDir, LOW);
  
  analogWrite(motorASpeed, searchSpeed);
  analogWrite(motorBSpeed, searchSpeed);
}

// Function to charge forward at the opponent
void attack() {
  // Both motors forward
  digitalWrite(motorADir, HIGH);
  digitalWrite(motorBDir, HIGH);
  
  analogWrite(motorASpeed, attackSpeed);
  analogWrite(motorBSpeed, attackSpeed);
}

// Function to completely stop (useful for edge detection if you add line sensors later)
void stopMotors() {
  analogWrite(motorASpeed, 0);
  analogWrite(motorBSpeed, 0);
}