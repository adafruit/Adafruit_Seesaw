// Read the ADC from a seesaw breakout on the host's default I2C bus.
#include "Adafruit_seesaw.h"

#define C011_PRODUCT_ID 6539
#define C011_ADC_MASK 0x000019FFUL  // seesaw pins 0-8, 11 and 12
// Other breakouts read a single pin: SAMD09: 2-4; ATtinyxy7: 0-3, 6, 7,
// 18-20; ATtinyxy6: 0-5, 14-16.
#define ANALOGIN 2

Adafruit_seesaw ss;
uint32_t adcMask = 0;
uint8_t row = 0;

void setup() {
  Serial.begin(115200);
  while (!Serial) {  // Wait for Serial Monitor; remove to run without USB.
    delay(10);
  }
  delay(250);

  Serial.print(F("Adafruit seesaw analog input\n\r"));

  if (!ss.begin()) {
    Serial.print(F("seesaw not found!\n\r"));
    while (true) delay(10);
  }
  uint16_t productID;
  uint8_t year, month, day;
  ss.getProdDatecode(&productID, &year, &month, &day);
  if (productID == C011_PRODUCT_ID) {
    adcMask = C011_ADC_MASK;
    Serial.print(F("C011 ADC mask: 0x"));
    Serial.print(adcMask, HEX);
    Serial.print(F("\n\rConnect a 0-3.3 V signal to any listed pin.\n\r"));
  }
}

void loop() {
  if (adcMask == 0) {  // Keep the single-pin example for other breakouts.
    Serial.print(ss.analogRead(ANALOGIN));
    Serial.print(F("\n\r"));
    delay(50);
    return;
  }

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
      Serial.print(ss.analogRead(pin));  // 0-1023
      Serial.print('\t');
    }
  }
  Serial.print(F("\n\r"));
  row++;
  if (row == 16) row = 0;
  delay(200);
}
