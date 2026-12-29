#include <U8g2lib.h>

// Height of your display in pixels: 64 for a 128x64 display, or 32 for a 128x32 display.
// Most 0.91" displays are 128x32. If the text looks squashed or has missing lines, change this.
#define OLED_HEIGHT 64

// Initialize the display using software I2C
#if OLED_HEIGHT == 32
U8G2_SSD1306_128X32_UNIVISION_F_SW_I2C u8g2(U8G2_R0, /* clock=*/ SCL, /* data=*/ SDA, /* reset=*/ U8X8_PIN_NONE);
#else
U8G2_SSD1306_128X64_NONAME_F_SW_I2C u8g2(U8G2_R0, /* clock=*/ SCL, /* data=*/ SDA, /* reset=*/ U8X8_PIN_NONE);
#endif

void setup() {
    u8g2.begin();
}

void loop() {
    u8g2.clearBuffer();                        // Clear the internal memory
    u8g2.setFont(u8g2_font_helvB12_tr);        // Use Helvetica Bold 12px

    // Draw text on the screen
#if OLED_HEIGHT == 32
    u8g2.drawStr(0, 13, "Hello World!");
    u8g2.drawStr(0, 29, "OLED Display");
#else
    u8g2.drawStr(0, 20, "Hello World!");
    u8g2.drawStr(0, 40, "OLED Display");
    u8g2.drawStr(0, 60, "Font Test");
#endif

    u8g2.sendBuffer();                         // Transfer internal memory to the display
    delay(1000);                               // Delay before refreshing
}
