#include "motor.h"
#include "mqtt_manager.h"
#include "secrets.h"
#include "buttons_manager.h"
#include "display_manager.h"
#include "leds_manager.h"

// You can actually use any of the GPIO available on your ESP32, these are used just as an example in the code (and because i'm using it haha)
// Motor pins
const int MOTOR_PIN_1 = 25;
const int MOTOR_PIN_2 = 26;

// Magnetic sensors pins
const int SENSOR_PIN_1 = 19;
const int SENSOR_PIN_2 = 18;
const int SENSOR_PIN_3 = 17;

// Buttons pin
const int B1_PIN = 32;
const int B2_PIN = 33;
const int B3_PIN = 27;

// LEDs pins
const int L1_PIN = 14;
const int L2_PIN = 13;
const int L3_PIN = 4;

int currentFloor = 1;
bool isMoving = false;

void onMotorStatusChanged(int floor, ElevatorDirection dir){
  updateDisplay(floor, dir);
  setLedState(floor, dir);

  const char* dirStr = "IDLE";
  if (dir == DIR_UP) dirStr = "UP";
  else if (dir == DIR_DOWN) dirStr = "DOWN";
  else if (dir == DIR_ERROR) dirStr = "ERROR";

  publishCurrentFloor(floor, dirStr);
}

void onMotorTick(){
  updateLeds();
}

void onFloorRequested(int targetFloor){
  if (isMoving){
    Serial.println("Elevator is busy. Ignoring command.");
    return;
  }

  isMoving = true;
  Serial.printf("Request received: move from %d to %d\n", currentFloor, targetFloor);

  currentFloor = initMotor(currentFloor, targetFloor);
  publishCurrentFloor(currentFloor);

  syncButtons();
  isMoving = false;
}

void setup() {
  Serial.begin(115200);
  
  setupDisplay();
  setupLeds(L1_PIN, L2_PIN, L3_PIN);
  setupMotor(MOTOR_PIN_1, MOTOR_PIN_2, SENSOR_PIN_1, SENSOR_PIN_2, SENSOR_PIN_3, onMotorStatusChanged, onMotorTick);
  setupButtons(B1_PIN, B2_PIN, B3_PIN, onFloorRequested);
  setupMqtt(SECRET_WIFI_SSID, SECRET_WIFI_PASS, onFloorRequested);

  updateDisplay(currentFloor, DIR_IDLE);
  setLedState(currentFloor, DIR_IDLE);
  handleMqtt();
  publishCurrentFloor(currentFloor);
}

void loop() {
  handleMqtt();
  handleButtons();
}
