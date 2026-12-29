#include "WiFi.h"
#include <U8g2lib.h>
#include <Wire.h>
#include "time.h"

// WiFi Credentials
const char* ssid = "your-ssid";         // WiFi network name (SSID)
const char* password = "your-password"; // WiFi password

// UK time, with the dates the clocks change. For other places, see
// https://github.com/nayarsystems/posix_tz_db/blob/master/zones.csv
const char* timeZone = "GMT0BST,M3.5.0/1,M10.5.0";

// NTP Servers
const char* ntpServer1 = "pool.ntp.org";
const char* ntpServer2 = "time.nist.gov";
const char* ntpServer3 = "ntp2d.mcc.ac.uk";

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

void drawWiFiIcon(int x, int y, int activeBars) {
  const int barWidth = 3;
  const int barGap = 2;
  const int barHeights[4] = {3, 5, 7, 9};
  int baseLine = y + 10;
  
  for (int i = 0; i < 4; i++) {
    int barX = x + i * (barWidth + barGap);
    int barHeight = barHeights[i];
    int barY = baseLine - barHeight;
    u8g2.drawFrame(barX, barY, barWidth, barHeight);
    if (i < activeBars) {
      if ((barWidth - 2) > 0 && (barHeight - 2) > 0)
        u8g2.drawBox(barX + 1, barY + 1, barWidth - 2, barHeight - 2);
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(10);

  // Initialize the OLED display.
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

  // Set timezone and configure NTP. The clocks change by themselves.
  showMessage("Getting time...");
  configTzTime(timeZone, ntpServer1, ntpServer2, ntpServer3);
}

void loop() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    Serial.println("Failed to obtain time");
    return;
  }

  // Format the time as "HH:MM"
  char timeString[9];
  strftime(timeString, sizeof(timeString), "%H:%M", &timeinfo);
  
  // Format the date as "DD/MM"
  char dateString[6];
  strftime(dateString, sizeof(dateString), "%d/%m", &timeinfo);

  // Map WiFi RSSI to active bars (0 to 4)
  // RSSI() returns 0 when disconnected, which would otherwise look like full signal
  int rssi = WiFi.RSSI();
  int bars = (WiFi.status() != WL_CONNECTED) ? 0 : (rssi >= -50) ? 4 : (rssi >= -60) ? 3 : (rssi >= -70) ? 2 : (rssi >= -80) ? 1 : 0;
  
  u8g2.clearBuffer();
  
  // Draw the WiFi icon in the top left
  drawWiFiIcon(2, (OLED_HEIGHT == 32) ? 0 : 2, bars);

  // Draw the date in the top right
  u8g2.setFont(u8g2_font_freedoomr10_mu);
  u8g2.setFontPosTop();
  u8g2.setFontRefHeightAll();
  int dateWidth = u8g2.getStrWidth(dateString);
  u8g2.setCursor(128 - dateWidth - 2, (OLED_HEIGHT == 32) ? 0 : 4);
  u8g2.print(dateString);

  // Draw the time in the center
#if OLED_HEIGHT == 32
  u8g2.setFont(u8g2_font_logisoso16_tn);
  u8g2.setFontPosBaseline();
  int timeY = 32;
#else
  u8g2.setFont(u8g2_font_freedoomr25_tn);
  u8g2.setFontPosTop();
  int timeY = 28;
#endif
  int timeWidth = u8g2.getStrWidth(timeString);
  int timeX = (128 - timeWidth) / 2;
  u8g2.setCursor(timeX, timeY);
  u8g2.print(timeString);

  u8g2.sendBuffer();
  delay(1000);
}
