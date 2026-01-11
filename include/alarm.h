#ifndef ALARM_H 
#define ALARM_H

#include <Arduino.h>

void setupBuzzer();
void beepBuzzer(int times);         // short beeps
void startContinuousBeep();         // for critical level
void stopBuzzer();

#endif
