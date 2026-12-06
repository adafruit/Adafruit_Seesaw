/*
 * This example shows how set GPIO interrupts on a seesaw.
 */

#include "Adafruit_seesaw.h"

// Wire seesaw INT (8 on SAMD09, INT on STM32C031/C051/G071) to Arduino pin 3.
// STM32C011 needs firmware with the interrupt output enabled on PC14.
// Pull INT up to the breakout's 3.3V with 10k, not to the host's 5V.
#define INT_PIN 3

Adafruit_seesaw ss;
uint8_t scanPin = 9;

void setup() {
  Serial.begin(115200);
  
  while (!Serial) delay(10);   // wait until serial port is opened
  
  if(!ss.begin()){
    Serial.println(F("seesaw not found!"));
    while(1) delay(10);
  }
  
  Serial.println(F("seesaw started OK!"));

  uint16_t productID = ss.getVersion() >> 16;
  // STM32C011, C031, C051, and G071 breakouts use the same pins here.
  if (productID == 6586 || productID == 6587 ||
      productID == 6588 || productID == 6589) {
    scanPin = 11;
  }
  uint32_t mask = 1UL << scanPin;
  Serial.print(F("Tap seesaw pin "));
  Serial.print(scanPin);
  Serial.print(F(" to GND to trigger an interrupt.\n\r"));

  pinMode(INT_PIN, INPUT);
  ss.pinModeBulk(mask, INPUT_PULLUP);
  ss.setGPIOInterrupts(mask, 1);
}

void loop() {
  if(!digitalRead(INT_PIN)){
    Serial.print(F("Interrupt fired! pin state: "));
    Serial.println(ss.digitalRead(scanPin));
  }
}
