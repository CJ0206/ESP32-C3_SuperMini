# ESP32-C3 SuperMini <a href='https://ko-fi.com/christianjameswatkins' target='_blank'><img height='35' align='right' style='border:0px;height:46px;' src='https://storage.ko-fi.com/cdn/kofi1.png?v1' border='0' alt='Buy Me a Coffee at ko-fi.com' /></a>

Below is a collection of random projects for the [ESP32-C3 SuperMini](https://www.aliexpress.com/item/1005007446928015.html).

To get started:
1. Download and install the [Arduino IDE](https://www.arduino.cc/en/software/).
2. Start the Arduino IDE.
3. Add the ESP32 board package to the Arduino IDE:
   - File > Preferences > Additional Boards Manager URLs: `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
   - Tools > Board > Board Manager > search for `esp32` > Install the one by `Espressif Systems`
   - Tools > Board > esp32 > select `ESP32C3 Dev Module`
   - Tools > USB CDC On Boot > select `Enabled`, so the serial monitor works
   - Tools > Port > select the relevant COM port, mine ended with `(ESP32 Family Device)`
4. Download the project you want and open its `.ino` file. The Arduino IDE needs each sketch in a folder of the same name, so accept when it offers to create one.
  
If you are having issues with the COM port not being recognised by the IDE try holding the `BOOT` button on the board, if that does not work try holding the `BOOT` and `RESET` buttons, release the `RESET` button, then release the `BOOT` button and the board should enter download mode. Each connection needs to re-enter the download mode.

If the program does not run after uploading, try pressing the `RESET` button to execute the upload.

If you are having issues with the serial port not printing to terminal ensure `USB CDC On Boot` is `Enabled` in the tools menu.

If the board will not connect to WiFi, check that your network is 2.4 GHz, as the ESP32-C3 cannot use 5 GHz. Some SuperMini boards also have a [poor antenna design](https://forum.arduino.cc/t/no-wifi-connect-with-esp32-c3-super-mini/1324046/13). Lowering the transmit power often helps, and there is a line in each WiFi sketch that you can uncomment to do this:
```
WiFi.setTxPower(WIFI_POWER_8_5dBm);
```

![image](https://github.com/user-attachments/assets/a565b22a-f6f6-4872-aef1-8c2c9e4095b3)


## [Flashing LED](LED_Flash.ino)

This code will turn the board's onboard LED on for one second, then off for one second.

The LED is on GPIO 8 and is active low, so `LOW` turns it on and `HIGH` turns it off.

## [WiFi Scan](WiFi_Scan.ino)

This code scans for available WiFi networks every 5 seconds and prints their details to the serial monitor. 

Go to Tools > Serial Monitor to view the output (or use the shortcut `Ctrl`+`Shift`+`M`)

You should see an output similar to the below:
```
Starting WiFi scan...
Scan complete
5 networks found
1: NETWORK1 (-46 dBm) *Secured
2: NETWORK2 (-56 dBm) *Secured
3: NETWORK3 (-73 dBm) Open
```

## [Connecting to Wifi](WiFi_Connect.ino)

This code will connect the board to a WiFi network using a predefined SSID and password. It starts by initializing serial communication, then attempts to connect to the specified WiFi network, displaying connection progress in the serial monitor. Once connected, it prints the device's assigned IP address. There is an empty loop at the end to run your own code.

Go to Tools > Serial Monitor to view the output (or use the shortcut `Ctrl`+`Shift`+`M`)

You should see an output similar to the below:
```
Connecting to WiFi...
.
WiFi connected!
IP Address: 192.168.1.22
```

## [Using a 0.91" OLED](OLED_0.91.ino)

To use a [0.91" I2C OLED](https://www.aliexpress.com/item/1005006365845676.html) with the [ESP32-C3 SuperMini](https://www.aliexpress.com/item/1005007446928015.html) you will need to wire the devices together:

| ESP32-C3 SuperMini | 0.91" OLED |
| -------------- | ---------- |
| 5V | VCC |
| GND | GND |
| SDA (GPIO 8) | SDA |
| SCL (GPIO 9) | SCL |

We'll also need to include the drivers for the OLED by going to:
Sketch > Include Library > Manage Libraries...

Search for `u8g2` and install the [library](https://github.com/olikraus/u8g2) by `oliver`

The sketches are set up for a display with 128x64 pixels. Most 0.91" displays are 128x32, so if the text looks squashed or has missing lines, change this line near the top of the sketch:
```
#define OLED_HEIGHT 32
```

GPIO 8 is also connected to the onboard LED, so the LED may flicker while the display is in use.

## [RTC](RTC.ino)

This code will display a simple real time clock (HH:MM:SS) and date (DD/MM) on a 0.91" I2C OLED.

Set your WiFi details in `ssid` and `password`. The time comes from the internet, and the clock moves between GMT and BST by itself. If you are outside the UK, change `timeZone` to the value for your area from [this list](https://github.com/nayarsystems/posix_tz_db/blob/master/zones.csv).

## [Retro RTC](RetroRTC.ino)

This code will display the WiFi signal of the [ESP32-C3 SuperMini](https://www.aliexpress.com/item/1005007446928015.html) across four bars in the top left of the [0.91" I2C OLED](https://www.aliexpress.com/item/1005006365845676.html), the date in the top right, and the time in the centre of the screen. It looks like a retro phone screen.

It uses the same WiFi and time zone settings as the RTC above.
