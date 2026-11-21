/*
 * Project: Smart Mountain Road Blind-Curve Safety and Speed Control System
 * Subsystem: Blind-Curve Collision Prevention & Warning System
 * Microcontroller: Arduino UNO
 * 
 * Description:
 * Monitors both sides (Side A and Side B) of a mountain hairpin / blind curve using
 * HC-SR04 ultrasonic sensors. Cross-controls traffic signal lights and buzzers to alert
 * approaching drivers in real-time, preventing head-on collisions on narrow turns.
 */

// --- Pin Assignments ---
// Side A
#define trigA 2
#define echoA 3
#define redA 4
#define greenA 5
#define buzzerA 10

// Side B
#define trigB 6
#define echoB 7
#define redB 8
#define greenB 9
#define buzzerB 11

// --- Variables ---
long duration;
int distance;
int threshold = 10; // detection distance in cm

void setup() {
  // Side A setup
  pinMode(trigA, OUTPUT);
  pinMode(echoA, INPUT);
  pinMode(redA, OUTPUT);
  pinMode(greenA, OUTPUT);
  pinMode(buzzerA, OUTPUT);

  // Side B setup
  pinMode(trigB, OUTPUT);
  pinMode(echoB, INPUT);
  pinMode(redB, OUTPUT);
  pinMode(greenB, OUTPUT);
  pinMode(buzzerB, OUTPUT);

  Serial.begin(9600);
}

// --- Function to get distance from ultrasonic sensor ---
int getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2; // convert to cm
  return distance;
}

void loop() {
  int distA = getDistance(trigA, echoA);
  int distB = getDistance(trigB, echoB);

  bool vehicleA = (distA > 0 && distA <= threshold);
  bool vehicleB = (distB > 0 && distB <= threshold);

  // --- Cross-Control Logic ---
  if (vehicleA && vehicleB) {
    // Both sides detect vehicle → both RED + buzzer ON
    digitalWrite(redA, HIGH);
    digitalWrite(greenA, LOW);
    digitalWrite(buzzerA, HIGH);

    digitalWrite(redB, HIGH);
    digitalWrite(greenB, LOW);
    digitalWrite(buzzerB, HIGH);
  }
  else if (vehicleA) {
    // Side A detects → Side B RED + buzzer ON, Side A GREEN
    digitalWrite(redB, HIGH);
    digitalWrite(greenB, LOW);
    digitalWrite(buzzerB, HIGH);

    digitalWrite(redA, LOW);
    digitalWrite(greenA, HIGH);
    digitalWrite(buzzerA, LOW);
  }
  else if (vehicleB) {
    // Side B detects → Side A RED + buzzer ON, Side B GREEN
    digitalWrite(redA, HIGH);
    digitalWrite(greenA, LOW);
    digitalWrite(buzzerA, HIGH);

    digitalWrite(redB, LOW);
    digitalWrite(greenB, HIGH);
    digitalWrite(buzzerB, LOW);
  }
  else {
    // No vehicles → both GREEN + buzzer OFF
    digitalWrite(redA, LOW);
    digitalWrite(greenA, HIGH);
    digitalWrite(buzzerA, LOW);

    digitalWrite(redB, LOW);
    digitalWrite(greenB, HIGH);
    digitalWrite(buzzerB, LOW);
  }

  delay(200); // small delay for stability
}
