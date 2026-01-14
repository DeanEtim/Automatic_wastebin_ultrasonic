/*
 * Author: Dean Etim (Radiant Tech Nig. Ltd.)
 * Last Updated: 09/03/2024
 */

#include <Servo.h>

// Pin Definitions
const int SERVO_PIN = 9;
const int TRIG_PIN = 5;
const int ECHO_PIN = 6;

// Constants
const unsigned long interval = 200;
const float proximityThreshold = 30.0;  // cm
const float conversionFactor = 0.0171;

// Globals variables
unsigned long lastReadTime = 0;
int distance = 0;
bool lidOpen = false;

Servo lidServo;

// Function Prototypes
void openLid();         // Opens the trashbin
void closeLid();        // Closes the trashbin
int measureDistance();  // measures the proximity of the person using the Ultrasonic sensor

void setup() {
  Serial.begin(115200);

  // Setup servo
  lidServo.attach(SERVO_PIN);
  lidServo.write(0);  // initial position

  // Setup ultrasonic pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void loop() {
  // Non-blocking distance check
  if (millis() - lastReadTime >= interval) {
    lastReadTime = millis();
    distance = measureDistance();
    Serial.print("Distance: ");
    Serial.println(distance);
  }

  // Open lid if object is detected and lid is closed
  if (distance <= proximityThreshold && !lidOpen) {
    openLid();
    lidOpen = true;
  }

  // Close lid if it was previously opened and object is far from the sensor
  if (lidOpen && distance > proximityThreshold) {
    closeLid();
    lidOpen = false;
  }
}

int measureDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH);
  return duration * conversionFactor;
}

void openLid() {
  for (int angle = 5; angle <= 90; ++angle) {
    lidServo.write(angle);
    delay(15);  
  }
}

void closeLid() {
  for (int angle = 90; angle >= 5; angle--) {
    lidServo.write(angle);
    delay(20);
  }
}
