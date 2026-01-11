#include "config.h"

// WiFi
const char* WIFI_SSID = "-Malaya-";
const char* WIFI_PASSWORD = "Mcmendoza2024!";

// SMS gateway
const String serverIP = "192.168.1.6";
const String apiKey   = "fPHwT7L4WuK8VraxE7EDp2MHSYgukbUC";

// Weather API
const String cityID = "1697377"; // Obando, Bulacan
const String weatherAPIKey = "39c5fff16f4dfe17cf5b40e49b1b9c8d";

// Tidal API (Stormglass)
const String stormglassApiKey = "43b60148-ed5f-11f0-b4de-0242ac130003-43b601c0-ed5f-11f0-b4de-0242ac130003";
const float stormglassLat = 14.7099f;
const float stormglassLon = 120.9367f;

// Recipients
const String recipients[] = {"09685203855", "09362800198"};
const int recipientCount = 2;

// SMS/weather timers
unsigned long lastSent = 0;
unsigned long interval = 120000;       // 2 minutes
unsigned long weatherInterval = 600000; // 10 minutes
unsigned long tideInterval = 10800000; // 3 hours
