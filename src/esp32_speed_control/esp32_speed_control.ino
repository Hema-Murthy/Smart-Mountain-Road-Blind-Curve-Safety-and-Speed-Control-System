/*
 * Project: Smart Mountain Road Blind-Curve Safety and Speed Control System
 * Subsystem: Vehicle Speed Measurement & Automated Barrier Gate Control
 * Microcontroller: ESP32 Dev Module
 * 
 * Required Libraries (Install via Arduino IDE Library Manager):
 * 1. LiquidCrystal I2C by Frank de Brabander
 * 2. ESP32Servo by Kevin Harrington
 * 
 * Description:
 * Measures vehicle approach speed across two HC-SR04 ultrasonic sensors spaced at 0.10 m (10 cm).
 * Calculates instantaneous speed in km/h using microsecond timing.
 * Displays speed and status on 16x2 I2C LCD, controls status LEDs, and triggers an automated
 * servo barrier / dynamic speed breaker when speed exceeds limit (10.0 km/h).
 */

#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>

// ---------------- CONFIG ----------------
const float DISTANCE_BETWEEN_SENSORS_M = 0.10; 
const float SPEED_LIMIT_KMH = 10.0;

// Ultrasonic Pins
#define TRIG1 14
#define ECHO1 12
#define TRIG2 27
#define ECHO2 26

// LEDs
#define LED_RED 4
#define LED_YELLOW 16
#define LED_GREEN 17

// Servo (360-degree continuous rotation)
#define SERVO_PIN 13
#define SERVO_STOP 90           // STOP
#define SERVO_CW 0              // Rotate clockwise
#define SERVO_CCW 180           // Rotate anticlockwise

// LCD (I2C address 0x27, 16 columns, 2 rows)
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo servoMotor;

unsigned long startTime = 0;
bool detectedSensor1 = false;
const int VEHICLE_THRESHOLD_CM = 12;
const unsigned long TIMEOUT = 5000000; // 5 seconds in microseconds

// ---------------- FUNCTIONS ----------------
long getDistance(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  long duration = pulseIn(echo, HIGH, 30000);
  if (duration == 0) return 400;
  return duration / 58;
}

void setLED(int r, int y, int g) {
  digitalWrite(LED_RED, r);
  digitalWrite(LED_YELLOW, y);
  digitalWrite(LED_GREEN, g);
}

// Continuous rotation control
void setBreaker(bool overspeed) {
  if (overspeed) {
    servoMotor.write(SERVO_CW);  // Rotate continuously
    Serial.println("Servo rotating (OVERSPEED)");
  } else {
    servoMotor.write(SERVO_STOP); // Stop servo
    Serial.println("Servo STOP (Normal speed)");
  }
}

void resetSystem() {
  detectedSensor1 = false;
  startTime = 0;
  servoMotor.write(SERVO_STOP);
  setLED(0, 0, 1);

  lcd.clear();
  lcd.print("Waiting Vehicle");
  lcd.setCursor(0, 1);
  lcd.print("Limit: 10 km/h");
}

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(115200);

  lcd.init();
  lcd.backlight();

  pinMode(TRIG1, OUTPUT);
  pinMode(ECHO1, INPUT);
  pinMode(TRIG2, OUTPUT);
  pinMode(ECHO2, INPUT);

  pinMode(LED_RED, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);

  servoMotor.attach(SERVO_PIN);
  servoMotor.write(SERVO_STOP);
  resetSystem();
}

// ---------------- LOOP ----------------
void loop() {

  long d1 = getDistance(TRIG1, ECHO1);
  long d2 = getDistance(TRIG2, ECHO2);

  // Sensor 1 detection
  if (!detectedSensor1 && d1 < VEHICLE_THRESHOLD_CM) {
    detectedSensor1 = true;
    startTime = micros();
    setLED(0, 1, 0);

    lcd.clear();
    lcd.print("Vehicle Detected");
  }

  // Sensor 2 detection
  if (detectedSensor1) {
    if (d2 < VEHICLE_THRESHOLD_CM) {
      unsigned long timeTaken = micros() - startTime;

      if (timeTaken < 1000) { resetSystem(); return; }

      float t = timeTaken / 1000000.0;
      float speed = (DISTANCE_BETWEEN_SENSORS_M / t) * 3.6;

      lcd.clear();
      lcd.print("Speed: ");
      lcd.print(speed, 1);
      lcd.print(" km/h");

      if (speed >= SPEED_LIMIT_KMH) {
        lcd.setCursor(0, 1);
        lcd.print("OVERSPEED!");
        setBreaker(true);   // rotate servo
        setLED(1, 0, 0);

      } else {
        lcd.setCursor(0, 1);
        lcd.print("Normal Speed");
        setBreaker(false);  // stop servo
        setLED(0, 0, 1);
      }

      delay(2500);
      resetSystem();
    }

    // Timeout
    if (micros() - startTime > TIMEOUT) {
      resetSystem();
    }
  }
}
