#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// Pins
#define TRIG_PIN 5
#define ECHO_PIN 18
#define LED_PIN 22
#define BUTTON_PIN 27
#define BUZZER_PIN 23

// WiFi
extern const char* WIFI_SSID;
extern const char* WIFI_PASSWORD;

// SMS gateway
extern const String serverIP;
extern const String apiKey;

// Weather API
extern const String cityID;
extern const String weatherAPIKey;

// Tidal API (Stormglass)
extern const String stormglassApiKey;
extern const float stormglassLat;
extern const float stormglassLon;

// Recipients
extern const String recipients[];
extern const int recipientCount;

// SMS/weather timer
extern unsigned long lastSent;
extern unsigned long interval;
extern unsigned long weatherInterval;
extern unsigned long tideInterval;

#endif
