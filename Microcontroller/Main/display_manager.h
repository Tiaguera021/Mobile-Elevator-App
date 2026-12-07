#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

enum ElevatorDirection{
  DIR_IDLE,
  DIR_UP,
  DIR_DOWN,
  DIR_ERROR
};

void setupDisplay();
void updateDisplay(int currentFloor, ElevatorDirection dir);

#endif