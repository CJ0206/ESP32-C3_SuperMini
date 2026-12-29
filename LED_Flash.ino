// The onboard LED is connected to GPIO 8.
// It is "active low", so it is on when the pin is LOW and off when it is HIGH.
const int ledPin = 8;

void setup() {
	// Set the LED pin as an output
	pinMode(ledPin, OUTPUT);
}

void loop() {
	digitalWrite(ledPin, LOW); // Turn the LED on
	delay(1000); // Wait for a second
	digitalWrite(ledPin, HIGH); // Turn the LED off
	delay(1000); // Wait for a second
}
