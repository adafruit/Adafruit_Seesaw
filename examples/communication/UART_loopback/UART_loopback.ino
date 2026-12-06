// Connect the seesaw breakout to your Arduino over STEMMA QT. On the breakout,
// jumper PA0 (TX) to PA1 (RX). No USB-UART adapter or INT wire is needed.
// The stock STM32C051 and STM32G071 firmware includes UART.
#include <Adafruit_seesaw.h>

Adafruit_seesaw ss;

void setup() {
  Serial.begin(115200);
  while (!Serial) delay(10); // Wait for Serial Monitor; remove for standalone use.
  delay(250);

  Serial.print(F("Adafruit seesaw breakout UART loopback\n\r"));

  if (!ss.begin()) {
    Serial.print(F("No seesaw found. Check the QT connection.\n\r"));
    while (true) delay(10);
  }
  if (!(ss.getOptions() & (1UL << SEESAW_SERCOM0_BASE))) {
    Serial.print(F("This seesaw firmware does not have UART enabled.\n\r"));
    while (true) delay(10);
  }
  ss.UARTSetBaud(9600);
}

void loop() {
  static uint8_t sent = 0;
  ss.write(sent);
  delay(10); // One UART byte takes about 1 ms at 9600 baud.
  uint8_t received = ss.readSercomData();

  Serial.print(F("Sent "));
  Serial.print(sent);
  Serial.print(F(", read "));
  Serial.print(received);
  if (received == sent) {
    Serial.print(F(" - PASS\n\r"));
  } else {
    Serial.print(F(" - FAIL: check the RX-TX jumper.\n\r"));
  }
  // An empty UART returns 255, so only send 0 through 254.
  sent++;
  if (sent == 255) sent = 0;
  delay(1000);
}
