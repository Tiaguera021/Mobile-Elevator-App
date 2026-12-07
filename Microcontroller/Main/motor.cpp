#include<Arduino.h>
#include "motor.h"

static int motorPin1;
static int motorPin2;

static int floorSensors [3];

// Some sensors may invert the logic to indicate that the magnet has been detected
const int SENSOR_TRIGGERED[3] = {LOW, HIGH, HIGH};

const int MAX_TRAVEL_TIME = 10000;

void setupMotor(int pin1, int pin2, int s1, int s2, int s3){
  motorPin1 = pin1;
  motorPin2 = pin2;

  floorSensors[0] = s1;
  floorSensors[1] = s2;
  floorSensors[2] = s3;

  pinMode(motorPin1, OUTPUT);
  pinMode(motorPin2, OUTPUT);

  for (int i = 0; i < 3; i++){
    pinMode(floorSensors[i], INPUT_PULLUP);
  }

  stopMotor();
}

void stopMotor(){
  digitalWrite(motorPin1, LOW);
  digitalWrite(motorPin2, LOW);
}

int initMotor(int currentLevel, int desiredLevel){
  int position = currentLevel;
  int destiny = desiredLevel;

  if (destiny < 1 || destiny > 3){
    Serial.println("Floor doesn't exist.");
    return position;
  }

  if (destiny == position){
    Serial.println("You are already on the selected floor!");
    return position;
  }

 // Config the sensors according to the desired floor
  int targetIndex = destiny - 1;
  int targetSensorPin = floorSensors[targetIndex];
  int targetState = SENSOR_TRIGGERED[targetIndex];

  Serial.printf("Estado dos pinos -> S1(19): %d | S2(18): %d | S3(21): %d\n",
                digitalRead(floorSensors[0]),
                digitalRead(floorSensors[1]),
                digitalRead(floorSensors[2]));


  // If the elevator already is in position with the sensor
  if (digitalRead(targetSensorPin) == targetState){
    stopMotor();
    Serial.println("Already aligned with target sensor!");
    return destiny;
  }

  if (position < destiny){
    Serial.println("Going Up!");
    digitalWrite(motorPin1, HIGH);
    digitalWrite(motorPin2, LOW);
  } else if (position > destiny) {
    Serial.println("Goind Down!");
    digitalWrite(motorPin1, LOW);
    digitalWrite(motorPin2, HIGH);
  }

  unsigned long startTime = millis();

  while(digitalRead(targetSensorPin) != targetState){
    if (millis() - startTime > MAX_TRAVEL_TIME){
      stopMotor();
      Serial.println("ERROR: Timeout! Sensor not reached!");
      return 0;
    }
    delay(5); // A pause for stability and to avoid ESP32 watchdog
  }

  stopMotor();
  Serial.println("You have reached your floor!");
  return destiny;
}