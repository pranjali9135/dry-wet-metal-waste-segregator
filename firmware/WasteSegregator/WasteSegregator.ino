/*
 * Dry, Wet and Metal Waste Segregator
 * -----------------------------------
 * Target board : Arduino UNO (ATmega328P)
 * Libraries    : CheapStepper (Library Manager), Servo (bundled with the Arduino IDE)
 *
 * Pin map (matches docs/hardware.md):
 *   D5  IR obstacle sensor OUT        (active LOW = object present)
 *   D6  Inductive proximity sensor    (INPUT_PULLUP, LOW = metal present)
 *   D7  Servo signal (flap/gate)
 *   D8..D11  ULN2003 IN1..IN4 (28BYJ-48 stepper)
 *   D12 Buzzer
 *   A0  Rain/moisture sensor analog output
 *
 * This is the firmware exactly as written by the project team. Only this
 * header comment has been added; the code below is unchanged.
 * See docs/firmware-behavior.md for what the code actually does.
 */

#include <CheapStepper.h>
#include <Servo.h>

Servo servo1;
#define ir 5
#define proxi 6
#define buzzer 12
#define rainSensor A0 // Rain sensor connected to analog pin

// Initialize the stepper motor with the correct pin configuration
CheapStepper stepper(8, 9, 10, 11);

void setup() {
  Serial.begin(9600);
  
  // Initialize pins
  pinMode(proxi, INPUT_PULLUP);
  pinMode(ir, INPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(rainSensor, INPUT);

  // Attach the servo and initialize it
  servo1.attach(7);
  stepper.setRpm(17);
  servo1.write(180); // Move servo to initial position
  delay(1000);
  servo1.write(70);
  delay(1000);
}

void loop() {
  int rainValue = analogRead(rainSensor); // Read the rain sensor value
  Serial.print("Rain Sensor Value: ");
  Serial.println(rainValue);

  int proximityState = digitalRead(proxi);
  Serial.print("Proximity Sensor State: ");
  Serial.println(proximityState);

  int irValue = digitalRead(ir);
  Serial.print("IR State: ");
  Serial.println(irValue);

  // Check proximity sensor (Metal detection)
  if (proximityState == 0) { // Metal object detected
    tone(buzzer, 1000, 500); // Single beep
    delay(1000);
    stepper.moveDegreesCW(240);
    delay(1000); 
    servo1.write(180);
    delay(1000);
    servo1.write(70);
    delay(1000);
    stepper.moveDegreesCCW(240);
    delay(1000); 
  } 
  
  // Check IR sensor (Dry and Wet detection)
  if (irValue == 0) {
    Serial.println("Object detected by IR sensor.");

    if (rainValue < 500) { // Adjust threshold as needed for dry detection
      Serial.println("Object is dry.");
      for (int i = 0; i < 2; i++) { // Two short beeps for dry detection
        tone(buzzer, 1000, 200);
        delay(300);
      }
      servo1.write(180); // Servo moves 180 degrees
      delay(1000);
      servo1.write(70); // Reset servo position
      delay(1000);
    } else {
      Serial.println("Object is wet.");
      for (int i = 0; i < 3; i++) { // Three short beeps for wet detection
        tone(buzzer, 1000, 200);
        delay(300);
      }
      stepper.moveDegreesCW(120); // Stepper moves 120 degrees clockwise
      delay(1000);
      servo1.write(180); // Servo moves 180 degrees
      delay(1000);
      servo1.write(70); // Reset servo position
      delay(1000);
      stepper.moveDegreesCCW(120); // Stepper returns to idle position
      delay(1000);
    }
  }
}
