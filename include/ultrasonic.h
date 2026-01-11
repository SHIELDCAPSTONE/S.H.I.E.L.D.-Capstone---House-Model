#ifndef ULTRASONIC_H
#define ULTRASONIC_H

#include <Arduino.h>

void setupUltrasonic();
float readDistance(); // returns distance in inches

#endif
