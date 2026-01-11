#ifndef SMS_H
#define SMS_H

#include <Arduino.h>

void setupSMS();
void loopSMS();
bool Getweather(String &weatherDesc, float &temp, float &feels, int &humidity, float &windSpeed);
bool sendSMS(String number, String message);
void sendWaterAlertSMS(float distance, int level, bool floatSwitchTriggered = false);
void sendPredictiveSMS(float distance, float rateInchPerMin, float targetDistanceInch, float minutesToTarget);

#endif

