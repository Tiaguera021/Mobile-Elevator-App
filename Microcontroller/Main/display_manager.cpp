#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "display_manager.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

static Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

static void drawArrow(bool up) {
  int cx = 96; 
  if (up) {
    display.fillTriangle(cx, 16, cx - 14, 34, cx + 14, 34, SSD1306_WHITE);
    display.fillRect(cx - 5, 34, 10, 16, SSD1306_WHITE);
  } else {
    display.fillRect(cx - 5, 16, 10, 16, SSD1306_WHITE);
    display.fillTriangle(cx, 50, cx - 14, 32, cx + 14, 32, SSD1306_WHITE);
  }
}

// Remember to use any terminal which is capable to comunicate using I²C protocol on your ESP32
void setupDisplay() {
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)){
    Serial.println("ERROR: SSD1306 allocation failed!");
    return;
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(18, 28);
  display.println("Starting Display...");
  display.display();
}

void updateDisplay(int currentFloor, ElevatorDirection dir){
  display.clearDisplay();
  
  // Header
  display.setTextSize(1);
  display.setCursor(0,0);
  display.println("Floor: ");

  // Number of the floor
  display.setTextSize(4);
  display.setCursor(16, 20);
  if (currentFloor > 0){
    display.print(currentFloor);
  } else {
    display.print("-");
  }

  // Arrow direction indicator
  if (dir == DIR_UP){
    drawArrow(true);
  } else if (dir == DIR_DOWN){
    drawArrow(false);
  } else if (dir == DIR_ERROR){
    display.setTextSize(1);
    display.setCursor(74, 28);
    display.print("ERROR!");
  } else {
    display.setTextSize(1);
    display.setCursor(74, 28);
    display.print("IDLE");
  }

  display.display();
}

