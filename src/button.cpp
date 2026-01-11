#include "button.h"
#include "config.h"

void setupButton() {
    pinMode(BUTTON_PIN, INPUT_PULLUP); // Active LOW
}

bool readButton() {
    return digitalRead(BUTTON_PIN) == LOW;
}
