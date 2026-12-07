#include <Arduino.h>
#include "leds_manager.h"

static int ledPins[3];
static ElevatorDirection currentDir = DIR_IDLE;
static int currentStep = 0;
static unsigned long lastAnimTime = 0;

const unsigned long ANIM_INTERVAL = 200;

static void setSingleLed(int index){
  for (int i = 0; i < 3; i++){
    digitalWrite(ledPins[i], (i == index) ? HIGH : LOW);
  }
}

void setupLeds(int l1, int l2, int l3){
  ledPins[0] = l1;
  ledPins[1] = l2;
  ledPins[2] = l3;

  for (int i = 0; i < 3; i++){
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }
}

void setLedState(int currentFloor, ElevatorDirection dir){
  currentDir = dir;
  lastAnimTime = millis();

  if (dir == DIR_IDLE){
    if (currentFloor >= 1 && currentFloor <= 3){
      setSingleLed(currentFloor - 1);
    }
  } else if (dir == DIR_UP){
    currentStep = 0;
    setSingleLed(currentStep);
  } else if (dir == DIR_DOWN){
    currentStep = 2;
    setSingleLed(currentStep);
  } else if (dir == DIR_ERROR){
    for (int i = 0; i < 3; i++) digitalWrite(ledPins[i], HIGH);
  }
}

void updateLeds(){
  if (currentDir != DIR_UP && currentDir != DIR_DOWN){
    return;
  }

  unsigned long now = millis();
  if (now - lastAnimTime >= ANIM_INTERVAL){
    lastAnimTime = now;

    if (currentDir == DIR_UP){
      currentStep = (currentStep + 1) % 3;
    } else if (currentDir == DIR_DOWN){
      currentStep = (currentStep + 2) % 3;
    }

    setSingleLed(currentStep);
  }
}