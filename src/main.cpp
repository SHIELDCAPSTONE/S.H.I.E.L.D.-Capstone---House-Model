#include <Arduino.h>
#include "pins.h"
#include "button.h"
#include "power.h"
#include "alarm.h"
#include "sms.h"
#include "ultrasonic.h"

// --- Adjustable thresholds (in inches) ---
// Smaller distance = higher alert
float CRITICAL_THRESHOLD  = 1.0;  // Critical level (power off + continuous buzzer)
float LEVEL2_THRESHOLD    = 2.0;  // Level 2 alert
float LEVEL1_THRESHOLD    = 4.0;  // Level 1 alert

// --- State variables ---
bool systemOn = true;
float distanceInch = 1000;

// Alert sent flags (one-time per level)
bool level1Sent   = false;
bool level2Sent   = false;
bool criticalSent = false;

void setup() {
    Serial.begin(115200);

    setupButton();      // pin 27
    setupPower();       // LED/MOSFET pin 22
    setupBuzzer();      // Buzzer pin 23
    setupUltrasonic();  // TRIG 5, ECHO 18
    setupSMS();         // WiFi + weather sync

    ledsOn();
    stopBuzzer();
}

void loop() {
    // Manual reset button
    if (readButton()) {
        if (!systemOn) {
            Serial.println("[BUTTON] Manual ON triggered");
            systemOn = true;
            ledsOn();
            stopBuzzer();

            level1Sent = false;
            level2Sent = false;
            criticalSent = false;
        }
        delay(500); // debounce
    }

    if (systemOn) {
        distanceInch = readDistance();
        Serial.print("Distance: "); Serial.println(distanceInch);

        // --- Critical Level ---
        if (!criticalSent && distanceInch <= CRITICAL_THRESHOLD) {
            Serial.println("[ALERT] CRITICAL! Power OFF");
            startContinuousBeep();
            sendWaterAlertSMS(distanceInch, 3); // critical SMS
            ledsOff();
            systemOn = false;
            criticalSent = true;
        }
        // --- Level 2 ---
        else if (!level2Sent && distanceInch <= LEVEL2_THRESHOLD) {
            Serial.println("[ALERT] Level 2");
            beepBuzzer(2);
            sendWaterAlertSMS(distanceInch, 2);
            level2Sent = true;
        }
        // --- Level 1 ---
        else if (!level1Sent && distanceInch <= LEVEL1_THRESHOLD) {
            Serial.println("[ALERT] Level 1");
            beepBuzzer(2);
            sendWaterAlertSMS(distanceInch, 1);
            level1Sent = true;
        }
    }

    loopSMS();
    delay(200);
}
