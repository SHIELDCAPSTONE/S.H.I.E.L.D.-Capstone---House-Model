#include "power.h"
#include "config.h"

void setupPower() {
    pinMode(LED_PIN, OUTPUT);
    ledsOn(); // system starts ON
}

void ledsOn() {
    digitalWrite(LED_PIN, HIGH);
}

void ledsOff() {
    digitalWrite(LED_PIN, LOW);
}
