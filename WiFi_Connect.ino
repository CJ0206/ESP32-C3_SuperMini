#include "WiFi.h"

const char* ssid = "your-ssid";   // WiFi network name (SSID)
const char* password = "your-password";   // WiFi password

void setup() {
    Serial.begin(115200);
    delay(10);

    Serial.println("\n\nConnecting to WiFi...");
    Serial.printf("SSID: %s\n", ssid);

    WiFi.begin(ssid, password);

    // If your board won't connect, try removing the // from the next line to lower the
    // transmit power. Some SuperMini boards have a poor antenna design.
    // WiFi.setTxPower(WIFI_POWER_8_5dBm);

    // Wait for connection
    unsigned long lastHint = millis();
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
        if (millis() - lastHint > 20000) {
            Serial.println("\nStill trying. Check the SSID and password, and that the network is 2.4 GHz.");
            lastHint = millis();
        }
    }

    Serial.println("\nWiFi connected!");
    Serial.printf("IP Address: %s\n", WiFi.localIP().toString().c_str());
}

void loop() {
    // Empty loop for now
}
