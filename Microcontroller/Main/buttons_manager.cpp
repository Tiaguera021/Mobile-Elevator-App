#include <Arduino.h>
#include "buttons_manager.h"

static int buttonsPins[3];
static int lastButtonState[3] = {HIGH, HIGH, HIGH};
static unsigned long lastDebounceTime[3] = {0, 0, 0};

static ButtonFloorCallback onButtonPressed = nullptr;
const unsigned long DEBOUNCE_DELAY = 50;

void setupButtons(int b1, int b2, int b3, ButtonFloorCallback callback){
  buttonsPins[0] = b1;
  buttonsPins[1] = b2;
  buttonsPins[2] = b3;
  onButtonPressed = callback;

  for (int i = 0; i < 3; i++){
    pinMode(buttonsPins[i], INPUT_PULLUP);
  }
}

void handleButtons(){
  unsigned long now = millis();

  for (int i = 0; i < 3; i++){
    int reading = digitalRead(buttonsPins[i]);

    if (reading == LOW && lastButtonState[i] == HIGH){
      if (now - lastDebounceTime[i] > DEBOUNCE_DELAY){
        lastDebounceTime[i] = now;

        if (onButtonPressed != nullptr){
          int targetFloor = i + 1;
          Serial.printf("Physical button pressed: Floor %d\n", targetFloor);
          onButtonPressed(targetFloor);
        }
      }
    }
    lastButtonState[i] = reading;
  }
}

void syncButtons(){
  for (int i = 0; i < 3; i++){
     lastButtonState[i] = digitalRead(buttonsPins[i]);
   }
}