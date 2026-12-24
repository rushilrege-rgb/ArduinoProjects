#include "SevSeg.h"
SevSeg display;

int buttonPin = A0;
unsigned long startTime = 0;
unsigned long elapsedTime = 0;
int buttonValOld = 1;
int buttonValNew;
int mode = 0;

void setup() {
  byte digitPins[] = {2, 3, 4, 5};
  byte segmentPins[] = {6, 7, 8, 9, 10, 12, 11, 13}; // A-G, DP
  display.begin(COMMON_ANODE, 4, digitPins, segmentPins, false);
  pinMode(buttonPin, INPUT_PULLUP);


}

void loop() {
  buttonValNew = digitalRead(buttonPin);



  if(mode == 0){
    if(buttonValOld == 0 && buttonValNew == 1){
      startTime = millis();
      mode = 1;
    }
  }

  else if(mode == 1){
    if(buttonValOld == 0 && buttonValNew == 1){
      elapsedTime = millis()-startTime;
      mode = 2;
    }
  }

  else{
    if(buttonValOld == 0 && buttonValNew == 1){
      elapsedTime = 0;
      mode = 0;
    }
  }

  if (mode == 1) elapsedTime = millis()-startTime;

  display.setNumber((long)((elapsedTime/100)%10000), 1);
  display.refreshDisplay();

  buttonValOld = buttonValNew;
}
