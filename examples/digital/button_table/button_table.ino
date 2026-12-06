// Upload to the host Arduino. Connect a stock seesaw GPIO breakout over I2C.
// Wire each button between a numbered GPIO and GND. Open Serial Monitor at 115200.
#include <Adafruit_seesaw.h>

#define SEESAW_I2C_ADDRESS 0x49  // Change if you strapped a different address.

// Each set bit is a button-capable header pin on the stock product.
struct Breakout {
  uint16_t productID;
  uint32_t buttonMask;
};
const Breakout breakouts[] = {
  {3657, 0x0300CE00UL}, // SAMD09:    9-11, 14-15, 24-25
  {5233, 0x001C73EFUL}, // ATtiny817: 0-3, 5-9, 12-14, 18-20
  {5681, 0x0001C8BFUL}, // ATtiny816: 0-5, 7, 11, 14-16 (6 is INT)
  {5690, 0x0001C8BFUL}, // ATtiny1616: same header as ATtiny816
  {6586, 0x000059FFUL}, // STM32C011: 0-8, 11-12, 14
  {6587, 0x003B99FFUL}, // STM32C031: 0-8, 11-12, 15-17, 19-21
  {6588, 0x003B99FCUL}, // STM32C051: 2-8, 11-12, 15-17, 19-21 (0-1 are UART)
  {6589, 0x003B99FCUL}, // STM32G071: same header and UART pins as STM32C051
};

Adafruit_seesaw ss;
uint32_t buttonMask = 0;
uint8_t row = 0;

void setup() {
  Serial.begin(115200);
  while (!Serial) {  // Wait for Serial Monitor; remove to run without USB.
    delay(10);
  }
  delay(250);

  Serial.print(F("Adafruit seesaw button table\n\r"));

  if (!ss.begin(SEESAW_I2C_ADDRESS)) {
    Serial.print(F("No seesaw found. Check the wiring and I2C address.\n\r"));
    while (true) delay(10);
  }
  uint16_t productID;
  uint8_t year, month, day;
  ss.getProdDatecode(&productID, &year, &month, &day);
  Serial.print(F("Product ID: "));
  Serial.print(productID);
  for (const Breakout &board : breakouts) {
    if (board.productID == productID) {
      buttonMask = board.buttonMask;
      break;
    }
  }
  if (buttonMask == 0) {
    Serial.print(F(" is not in the table. No pins configured.\n\r"));
    while (true) delay(10);
  }
  Serial.print(F("  GPIO mask: 0x"));
  Serial.print(buttonMask, HEX);
  Serial.print(F("\n\rX = pressed, . = released\n\r"));
  ss.pinModeBulk(buttonMask, INPUT_PULLUP);
}

void loop() {
  // One bulk read samples all buttons for this row. Bit N is seesaw pin N.
  uint32_t levels = ss.digitalReadBulk(buttonMask);
  if (row == 0) {
    for (uint8_t pin = 0; pin < 32; pin++) {
      if (buttonMask & (1UL << pin)) {
        Serial.print(pin);
        Serial.print('\t');
      }
    }
    Serial.print(F("\n\r"));
  }
  for (uint8_t pin = 0; pin < 32; pin++) {
    uint32_t bit = 1UL << pin;
    if (buttonMask & bit) {
      if (levels & bit) {
        Serial.print('.');
      } else {
        Serial.print('X');
      }
      Serial.print('\t');
    }
  }
  Serial.print(F("\n\r"));
  row++;
  if (row == 16) row = 0;
  delay(100);
}
