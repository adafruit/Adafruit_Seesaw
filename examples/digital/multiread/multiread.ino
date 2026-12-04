/*
 * This example shows how to read multiple pins at once on a seesaw.
 */

#include "Adafruit_seesaw.h"

Adafruit_seesaw ss;

uint32_t mask;

void setup() {
  Serial.begin(9600);
  
  if(!ss.begin()){
    Serial.println("ERROR!");
    while(1) delay(1);
  }
  else Serial.println("seesaw started");
  
  uint16_t productID = ss.getVersion() >> 16;
  uint8_t firstPin = 8;
  if (productID == 6539 || productID == 6540) { // STM32C011 or STM32C031 breakout
    firstPin = 5;
  }
  mask = 0b111UL << firstPin;
  Serial.print(F("Reading seesaw pins "));
  Serial.print(firstPin);
  Serial.print(F(" through "));
  Serial.print(firstPin + 2);
  Serial.print(F(".\n\r"));
  ss.pinModeBulk(mask, INPUT);
}

void loop() {
  Serial.println(ss.digitalReadBulk(mask), BIN);
  delay(500);
}
