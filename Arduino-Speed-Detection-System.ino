#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pins
#define SENSOR_1_PIN 2
#define SENSOR_2_PIN 3
#define BUZZER_PIN 11

// Variables
volatile unsigned long timeSensor1 = 0;
volatile unsigned long timeSensor2 = 0;
volatile bool sensor1Triggered = false;
volatile bool sensor2Triggered = false;

// Distance (meters)
const float distanceBetweenSensors = 0.2;

float speed = 0;

void setup() {

  lcd.init();
  lcd.backlight();

  pinMode(SENSOR_1_PIN, INPUT);
  pinMode(SENSOR_2_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);

  lcd.setCursor(0, 0);
  lcd.print("Speed System");
  delay(2000);
  lcd.clear();

  attachInterrupt(digitalPinToInterrupt(SENSOR_1_PIN), sensor1ISR, FALLING);
  attachInterrupt(digitalPinToInterrupt(SENSOR_2_PIN), sensor2ISR, FALLING);
}

void loop() {

  if (sensor1Triggered && sensor2Triggered && timeSensor2 > timeSensor1) {

    unsigned long timeDifference = timeSensor2 - timeSensor1;

    sensor1Triggered = false;
    sensor2Triggered = false;

    lcd.clear();

    if (timeDifference > 0) {

      speed = distanceBetweenSensors / (timeDifference / 1000000.0);
      float speed_kmh = speed * 3.6;

      lcd.setCursor(0, 0);
      lcd.print("Speed:");
      lcd.print(speed_kmh, 1);
      lcd.print("km/h");

      lcd.setCursor(0, 1);

      if (speed_kmh > 5) {
        lcd.print("OVER SPEED!");
        digitalWrite(BUZZER_PIN, HIGH);
      } 
      else {
        lcd.print("Normal Speed");
        digitalWrite(BUZZER_PIN, LOW);
      }

    } else {
      lcd.setCursor(0, 0);
      lcd.print("Error!");
    }

    delay(1000);
    digitalWrite(BUZZER_PIN, LOW);
  }
}

// ISR Sensor 1
void sensor1ISR() {
  if (!sensor1Triggered) {
    timeSensor1 = micros();
    sensor1Triggered = true;
  }
}

// ISR Sensor 2
void sensor2ISR() {
  if (sensor1Triggered && !sensor2Triggered) {
    timeSensor2 = micros();
    sensor2Triggered = true;
  }
}