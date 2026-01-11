#include "alarm.h"
#include "config.h"

void setupBuzzer() {
    pinMode(BUZZER_PIN, OUTPUT);
    digitalWrite(BUZZER_PIN, HIGH); // active-low buzzer OFF
}

void beepBuzzer(int times) {
    for (int i = 0; i < times; i++) {
        digitalWrite(BUZZER_PIN, LOW);
        delay(200);
        digitalWrite(BUZZER_PIN, HIGH);
        delay(200);
    }
}

void startContinuousBeep() {
    digitalWrite(BUZZER_PIN, LOW); // continuous ON
}

void stopBuzzer() {
    digitalWrite(BUZZER_PIN, HIGH); // OFF
}
