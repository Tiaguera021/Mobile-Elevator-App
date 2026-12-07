#ifndef BUTTONS_MANAGER_H
#define BUTTONS_MANAGER_H

typedef void (*ButtonFloorCallback) (int targetFloor);

void setupButtons(int b1, int b2, int b3, ButtonFloorCallback callback);
void handleButtons();
void syncButtons();

#endif