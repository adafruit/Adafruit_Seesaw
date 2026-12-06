// Echo characters from an external UART terminal using a UART-enabled seesaw.
// Stock Crickit firmware does not expose the UART and INT used here.
// For a breakout with TX jumpered to RX instead, use UART_loopback.
// Cross the adapter's 3.3 V TX/RX with seesaw RX/TX and connect GND.
// Wire seesaw INT to Arduino D3 with a pull-up to 3.3 V.
#include <Adafruit_seesaw.h>

Adafruit_seesaw ss;
const uint8_t intPin = 3;

void setup() {
  Serial.begin(9600);
  pinMode(intPin, INPUT);
  if (!ss.begin()) {
    Serial.print(F("No seesaw found. Check the I2C connection.\n\r"));
    while (true) delay(10);
  }
  ss.UARTSetBaud(9600);
  ss.enableSercomDataRdyInterrupt();
  Serial.print(F("Adafruit seesaw UART echo: type in the UART terminal at 9600 baud.\n\r"));
}

void loop() {
  if (digitalRead(intPin) == LOW) {
    char received = ss.readSercomData();
    Serial.write(received);
    delayMicroseconds(100);
    ss.write(received);
  }
}
