#include "ultrasonic.h"
#include "config.h"

void setupUltrasonic() {
    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);
    digitalWrite(TRIG_PIN, LOW);
}

float readDistance() {
    // Trigger pulse
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    // Read echo
    long duration = pulseIn(ECHO_PIN, HIGH, 30000); // 30 ms timeout
    float distanceInch = (duration * 0.0343 / 2) / 2.54;

    if (distanceInch == 0) distanceInch = 1000; // fallback for no reading
    return distanceInch;
}
