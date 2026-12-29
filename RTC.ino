#include "WiFi.h"
#include <U8g2lib.h>
#include <Wire.h>
#include "time.h"

// WiFi Credentials
const char* ssid = "your-ssid";   // WiFi network name (SSID)
const char* password = "your-password";   // WiFi password

// UK time, with the dates the clocks change. For other places, see
// https://github.com/nayarsystems/posix_tz_db/blob/master/zones.csv
const char* timeZone = "GMT0BST,M3.5.0/1,M10.5.0";

// NTP Server
const char* ntpServer = "pool.ntp.org";

// Height of your display in pixels: 64 for a 128x64 display, or 32 for a 128x32 display.
// Most 0.91" displays are 128x32. If the text looks squashed or has missing lines, change this.
#define OLED_HEIGHT 64

// OLED Display Setup (using software I2C)
#if OLED_HEIGHT == 32
U8G2_SSD1306_128X32_UNIVISION_F_SW_I2C u8g2(U8G2_R0, /* clock=*/ SCL, /* data=*/ SDA, /* reset=*/ U8X8_PIN_NONE);
#else
U8G2_SSD1306_128X64_NONAME_F_SW_I2C u8g2(U8G2_R0, /* clock=*/ SCL, /* data=*/ SDA, /* reset=*/ U8X8_PIN_NONE);
#endif

// Show a short message in the middle of the screen
void showMessage(const char* message) {
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_helvB10_tr);
    u8g2.setFontPosBaseline();
    u8g2.setCursor((128 - u8g2.getStrWidth(message)) / 2, OLED_HEIGHT / 2 + 5);
    u8g2.print(message);
    u8g2.sendBuffer();
}

void setup() {
    Serial.begin(115200);
    delay(10);

    // Initialize OLED Display
    u8g2.begin();
    showMessage("Connecting...");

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

    // Get the time from NTP and set the timezone
    showMessage("Getting time...");
    configTzTime(timeZone, ntpServer);
}

void loop() {
    struct tm timeinfo;
    if (!getLocalTime(&timeinfo)) {
        Serial.println("Failed to obtain time");
        return;
    }

    // Only redraw when the second changes, so no seconds are skipped
    static int lastSecond = -1;
    if (timeinfo.tm_sec == lastSecond) {
        delay(20);
        return;
    }
    lastSecond = timeinfo.tm_sec;

    // Format Time & Date
    char timeString[10];
    strftime(timeString, sizeof(timeString), "%H:%M:%S", &timeinfo);

    char dateString[6];
    strftime(dateString, sizeof(dateString), "%d/%m", &timeinfo);

    // Display on OLED
    const int y = (OLED_HEIGHT == 32) ? 23 : 40;
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_helvB14_tf); // Set font

    u8g2.setCursor(2, y);   // Time (left)
    u8g2.print(timeString);

    u8g2.setCursor(128 - u8g2.getStrWidth(dateString) - 2, y);   // Date (right)
    u8g2.print(dateString);

    u8g2.sendBuffer();
}
