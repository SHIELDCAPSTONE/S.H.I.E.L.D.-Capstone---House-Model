#include "config.h"
#include "sms.h"
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "alarm.h"

static String tideSummary = "Tide: UNAVAILABLE";
static String nextHighTideSummary = "Next High Tide: UNAVAILABLE";
static unsigned long lastTideFetch = 0;

static float metersToFeet(float meters) {
    return meters * 3.28084f;
}

static String formatTimestamp() {
    struct tm timeinfo;
    if (getLocalTime(&timeinfo)) {
        char buf[32];
        strftime(buf, sizeof(buf), "%m/%d/%y | %I:%M %p", &timeinfo);
        return String(buf);
    }
    return String("Unknown time");
}

static String formatIsoToLocal(const String &iso) {
    int y = 0, mo = 0, d = 0, h = 0, mi = 0, s = 0;
    if (sscanf(iso.c_str(), "%d-%d-%dT%d:%d:%d", &y, &mo, &d, &h, &mi, &s) != 6) {
        return iso;
    }

    tm t = {};
    t.tm_year = y - 1900;
    t.tm_mon = mo - 1;
    t.tm_mday = d;
    t.tm_hour = h;
    t.tm_min = mi;
    t.tm_sec = s;

    time_t epoch = mktime(&t) + (8 * 3600);
    tm localTime = {};
    localtime_r(&epoch, &localTime);

    char buf[32];
    strftime(buf, sizeof(buf), "%m/%d/%y | %I:%M %p", &localTime);
    return String(buf);
}

static bool fetchTideSummary() {
    time_t now = time(nullptr);
    if (now < 100000) {
        Serial.println("[TIDE] Time not synced yet, skipping fetch");
        return false;
    }

    long start = static_cast<long>(now);
    long end = static_cast<long>(now + 24 * 3600);

    String url = "https://api.stormglass.io/v2/tide/sea-level/point?lat=" +
                 String(stormglassLat, 4) + "&lng=" + String(stormglassLon, 4) +
                 "&params=seaLevel&start=" + String(start) + "&end=" + String(end);

    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient http;
    http.begin(client, url);
    http.addHeader("Authorization", stormglassApiKey);

    int code = http.GET();
    Serial.println("[TIDE] HTTP code: " + String(code));
    if (code != 200) {
        String err = http.getString();
        Serial.println("[TIDE] Response: " + err);
        http.end();
        return false;
    }

    String payload = http.getString();
    Serial.println("[TIDE] Payload: " + payload);
    DynamicJsonDocument doc(4096);

    if (deserializeJson(doc, payload)) {
        http.end();
        return false;
    }

    JsonArray data = doc["data"].as<JsonArray>();
    if (data.isNull() || data.size() == 0) {
        http.end();
        return false;
    }

    float currentSeaLevel = NAN;
    String currentTimeStr;
    float nextHighSeaLevel = NAN;
    String nextHighTimeStr;

    for (JsonObject entry : data) {
        float seaLevel = NAN;
        if (entry["seaLevel"].is<float>() || entry["seaLevel"].is<int>()) {
            seaLevel = entry["seaLevel"].as<float>();
        } else if (entry["sg"].is<float>() || entry["sg"].is<int>()) {
            seaLevel = entry["sg"].as<float>();
        }

        const char* timeStr = entry["time"] | "";
        if (isnan(seaLevel) || !strlen(timeStr)) {
            continue;
        }

        String localTimeStr = formatIsoToLocal(String(timeStr));
        if (isnan(currentSeaLevel)) {
            currentSeaLevel = seaLevel;
            currentTimeStr = localTimeStr;
        } else if (seaLevel > nextHighSeaLevel || isnan(nextHighSeaLevel)) {
            nextHighSeaLevel = seaLevel;
            nextHighTimeStr = localTimeStr;
        }
    }

    if (isnan(currentSeaLevel)) {
        http.end();
        return false;
    }

    tideSummary = "Tide (sea level): " + String(metersToFeet(currentSeaLevel), 2) + " ft at " +
                  (currentTimeStr.length() ? currentTimeStr : String("Unknown time"));
    if (!isnan(nextHighSeaLevel)) {
        nextHighTideSummary = "Next High Tide: " + String(metersToFeet(nextHighSeaLevel), 2) + " ft at " +
                              (nextHighTimeStr.length() ? nextHighTimeStr : String("Unknown time"));
    } else {
        nextHighTideSummary = "Next High Tide: UNAVAILABLE";
    }

    http.end();
    return true;
}

static void updateTideIfNeeded() {
    unsigned long now = millis();
    if (lastTideFetch == 0 || now - lastTideFetch >= tideInterval) {
        lastTideFetch = now;
        Serial.println("[TIDE] Fetching tide data...");
        if (!fetchTideSummary()) {
            Serial.println("[TIDE] Fetch failed");
        } else {
            Serial.println("[TIDE] Fetch ok");
        }
    }
}

// --- Setup WiFi and NTP ---
void setupSMS() {
    Serial.println("Connecting to WiFi...");
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    int retries = 0;
    while (WiFi.status() != WL_CONNECTED && retries < 20) {
        delay(300);
        retries++;
    }

    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("WiFi Connected! IP: " + WiFi.localIP().toString());
    } else {
        Serial.println("Failed to connect WiFi!");
        return;
    }

    // Configure NTP (UTC+8)
    configTime(8 * 3600, 0, "pool.ntp.org", "time.nist.gov");

    struct tm timeinfo;
    int timeRetries = 0;
    while (!getLocalTime(&timeinfo) && timeRetries < 10) {
        delay(1000);
        timeRetries++;
    }

    if (timeRetries >= 10)
        Serial.println("Failed to get time!");
    else
        Serial.println("Time synchronized.");
}

// --- Send weather SMS every weatherInterval ---
void loopSMS() {
    unsigned long now = millis();

    if (now - lastSent >= weatherInterval || lastSent == 0) {
        lastSent = now;

        Serial.println("[SMS] Preparing weather message...");

        updateTideIfNeeded();

        String desc;
        float temp, feels, wind;
        int humidity;

        bool ok = Getweather(desc, temp, feels, humidity, wind);

        String message = "S.H.I.E.L.D SYSTEM UPDATE\n";
        message += "Location: Obando, Bulacan\n";
        message += "Time: " + formatTimestamp() + "\n\n";

        if (ok) {
            message += "Weather: " + desc + "\n";
            message += "Temp: " + String(temp, 1) + " C (feels " + String(feels, 1) + " C)\n";
            message += "Humidity: " + String(humidity) + "% | Wind: " + String(wind, 1) + " m/s\n";
        } else {
            message += "Weather Data: UNAVAILABLE\n";
        }

        message += "Tidal Update: " + tideSummary + "\n";
        message += nextHighTideSummary + "\n";
        message += "\nStay safe! - S.H.I.E.L.D. System";

        for (int i = 0; i < recipientCount; i++) {
            sendSMS(recipients[i], message);
            delay(3000);
        }
    }
}

// --- Fetch weather from OpenWeatherMap ---
bool Getweather(String &weatherDesc, float &temp, float &feels, int &humidity, float &windSpeed) {
    HTTPClient http;
    String url = "http://api.openweathermap.org/data/2.5/weather?id=" +
                 cityID + "&appid=" + weatherAPIKey + "&units=metric";

    http.begin(url);
    int code = http.GET();
    if (code != 200) {
        http.end();
        return false;
    }

    String payload = http.getString();
    DynamicJsonDocument doc(2048);

    if (deserializeJson(doc, payload)) {
        http.end();
        return false;
    }

    weatherDesc = doc["weather"][0]["description"].as<String>();
    temp        = doc["main"]["temp"].as<float>();
    feels       = doc["main"]["feels_like"].as<float>();
    humidity    = doc["main"]["humidity"].as<int>();
    windSpeed   = doc["wind"]["speed"].as<float>();

    http.end();
    return true;
}

// --- Send SMS ---
bool sendSMS(String number, String message) {
    HTTPClient http;
    String url = "http://" + serverIP + ":8080/send-sms";

    http.begin(url);
    http.addHeader("Content-Type", "application/json");
    http.addHeader("Accept", "application/json");
    http.addHeader("X-API-Key", apiKey);

    message.replace("\n", "\\n");
    String body = "{\"recipient\":\"" + number + "\",\"message\":\"" + message + "\"}";

    int code = http.POST(body);
    http.end();

    if (code == 200) {
        Serial.println("[SMS] Sent to " + number);
        return true;
    } else {
        Serial.println("[SMS] Failed! Code: " + String(code));
        return false;
    }
}

// --- Water alert SMS ---
void sendWaterAlertSMS(float distance, int level, bool floatSwitchTriggered) {
    updateTideIfNeeded();

    String message = "S.H.I.E.L.D WATER ALERT\n";
    message += "Location: Obando, Bulacan\n";
    message += "Time: " + formatTimestamp() + "\n\n";

    message += "Sensor Distance: " + String(distance, 1) + " inches\n";
    if (floatSwitchTriggered) {
        message += "Trigger: Float switch activated\n";
    }
    message += "Tidal Update: " + tideSummary + "\n\n";

    message += "\n";

    if (level == 1) {
        message += "ALERT LEVEL: LOW\n";
        message += "Status: Initial water presence detected.\n";
        message += "Action: Monitor conditions closely.\n";
    }
    else if (level == 2) {
        message += "ALERT LEVEL: MODERATE\n";
        message += "Status: Rising water level detected.\n";
        message += "Action: Prepare safety measures.\n";
    }
    else if (level == 3) {
        message += "ALERT LEVEL: CRITICAL\n";
        message += "Status: Dangerous water level detected.\n";
        message += "Action: POWER HAS BEEN DISCONNECTED.\n";
        message += "Do NOT restore power until conditions are safe.\n";
    }

    message += "\nStay safe! - S.H.I.E.L.D. System";

    for (int i = 0; i < recipientCount; i++) {
        sendSMS(recipients[i], message);
        delay(2000);
    }
}

void sendPredictiveSMS(float distance, float rateInchPerMin, float targetDistanceInch, float minutesToTarget) {
    String message = "S.H.I.E.L.D PREDICTIVE ALERT\n";
    message += "Location: Obando, Bulacan\n";
    message += "Time: " + formatTimestamp() + "\n\n";

    message += "Current Distance: " + String(distance, 1) + " inches\n";
    message += "Rise Rate: " + String(rateInchPerMin, 2) + " in/min\n";

    if (minutesToTarget >= 0.0f) {
        message += "Forecast: " + String(targetDistanceInch, 1) + " inches in ";
        message += String(minutesToTarget, 1) + " min (trend).\n";
    } else {
        message += "Forecast: UNAVAILABLE (rate too low)\n";
    }

    String desc;
    float temp, feels, wind;
    int humidity;
    if (Getweather(desc, temp, feels, humidity, wind)) {
        message += "\nWeather: " + desc + "\n";
        message += "Temp: " + String(temp, 1) + " C | Feels: " + String(feels, 1) + " C\n";
        message += "Humidity: " + String(humidity) + "% | Wind: " + String(wind, 1) + " m/s\n";
    } else {
        message += "\nWeather: UNAVAILABLE\n";
    }

    message += "\nS.H.I.E.L.D Monitoring System";

    for (int i = 0; i < recipientCount; i++) {
        sendSMS(recipients[i], message);
        delay(2000);
    }
}
