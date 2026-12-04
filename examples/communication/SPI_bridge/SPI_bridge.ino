// STM32C011/C031: load the example_spi peripheral firmware, not the stock image.
// For loopback, connect seesaw pin 7 (PA7/MOSI) to pin 6 (PA6/MISO).
// Use 3.3 V logic on the SPI pins.
// PA4 is chip-select and PA5 is clock. Use separate GPIOs for display D/C,
// reset, and BUSY when adapting the bridge to an e-paper display.
#include <seesaw_spi.h>

seesaw_SPI bridge;

void setup() {
  Serial.begin(115200);
  // Wait for Serial Monitor on native-USB boards. Remove this for standalone use.
  while (!Serial) delay(10);
  delay(250);
  Serial.print("Adafruit seesaw SPI bridge\n\r");

  if (!bridge.begin() || !bridge.beginSPI(1000000, 0)) {
    Serial.print("SPI bridge did not start. Check the wiring and SPI firmware.\n\r");
    while (true) delay(10);
  }
  Serial.print("Actual SPI clock: ");
  Serial.print(bridge.getSPIClockFrequency());
  Serial.print(" Hz\n\r");
}

void loop() {
  uint8_t sent[] = {0x00, 0x55, 0xAA, 0xFF};
  uint8_t received[sizeof(sent)];
  // Larger buffers are chunked automatically. Pass NULL for received to write
  // only. The last two optional arguments keep CS low across separate calls:
  // transfer(command, NULL, commandLength, true, false), change D/C, then
  // transfer(data, NULL, dataLength, false, true).
  if (bridge.transfer(sent, received, sizeof(sent))) {
    Serial.print("Received:");
    for (uint8_t value : received) {
      Serial.print(' ');
      Serial.print(value, HEX);
    }
    Serial.print("\n\r");
  } else {
    Serial.print("SPI transfer error: ");
    Serial.print(bridge.getLastSPIError());
    Serial.print("\n\r");
    bridge.beginSPI(1000000, 0);
  }
  delay(1000);
}
