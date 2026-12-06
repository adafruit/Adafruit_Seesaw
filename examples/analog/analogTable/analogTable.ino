// Connect a stock seesaw GPIO breakout over I2C and open Serial Monitor at 115200.
// Apply a voltage between GND and the breakout's I/O supply to a listed pin.
#include <Adafruit_seesaw.h>

#define SEESAW_I2C_ADDRESS 0x49  // Change if your breakout uses a different address.

// Bit N is set when seesaw pin N is an analog input on the breakout header.
struct Breakout {
  uint16_t productID;
  uint32_t adcMask;
};
const Breakout breakouts[] = {
  {3657, 0x0000001CUL}, // SAMD09:     2-4
  {5233, 0x001C00CFUL}, // ATtiny817:  0-3, 6-7, 18-20
  {5681, 0x0001C03FUL}, // ATtiny816:  0-5, 14-16
  {5690, 0x0001C03FUL}, // ATtiny1616: 0-5, 14-16
  {6586, 0x000019FFUL}, // STM32C011:  0-8, 11-12
  {6587, 0x000319FFUL}, // STM32C031:  0-8, 11-12, 16-17
  {6588, 0x000319FCUL}, // STM32C051:  2-8, 11-12, 16-17 (0-1 are UART)
  {6589, 0x000300FCUL}, // STM32G071:  2-7, 16-17 (0-1 are UART)
};

Adafruit_seesaw ss;
uint32_t adcMask = 0;
uint8_t row = 0;

void setup() {
  Serial.begin(115200);
  while (!Serial) {  // Wait for Serial Monitor; remove to run without USB.
    delay(10);
  }
  delay(250);

  Serial.print(F("Adafruit seesaw analog table\n\r"));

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
      adcMask = board.adcMask;
      break;
    }
  }
  if (adcMask == 0) {
    Serial.print(F(" is not in the table. No analog pins read.\n\r"));
    while (true) delay(10);
  }
  Serial.print(F("  ADC mask: 0x"));
  Serial.print(adcMask, HEX);
  Serial.print(F("\n\rReadings: 0-1023. Column labels are seesaw pin numbers.\n\r"));
}

void loop() {
  if (row == 0) {
    for (uint8_t pin = 0; pin < 32; pin++) {
      if (adcMask & (1UL << pin)) {
        Serial.print(pin);
        Serial.print('\t');
      }
    }
    Serial.print(F("\n\r"));
  }

  for (uint8_t pin = 0; pin < 32; pin++) {
    if (adcMask & (1UL << pin)) {
      Serial.print(ss.analogRead(pin));
      Serial.print('\t');
    }
  }
  Serial.print(F("\n\r"));
  row++;
  if (row == 16) row = 0;
  delay(200);
}
