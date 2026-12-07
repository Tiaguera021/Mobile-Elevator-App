#ifndef LEDS_MANAGER_H
#define LEDS_MANAGER_H
#include "display_manager.h"

void setupLeds(int l1, int l2, int l3);
void setLedState(int currentFloor, ElevatorDirection dir);
void updateLeds();

#endif