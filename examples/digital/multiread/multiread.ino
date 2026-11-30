/*
 * This example shows how to read multiple pins at once on a seesaw.
 */

#include "Adafruit_seesaw.h"

Adafruit_seesaw ss;

// On STM32C031, set firstPin to 5 to read 5, 6, 7; there are no pins 9 or 10.
const uint8_t firstPin = 8;
uint32_t mask = 0b111UL << firstPin;

void setup() {
  Serial.begin(9600);
  
  if(!ss.begin()){
    Serial.println("ERROR!");
    while(1) delay(1);
  }
  else Serial.println("seesaw started");
  
  ss.pinModeBulk(mask, INPUT);
}

void loop() {
  Serial.println(ss.digitalReadBulk(mask), BIN);
  delay(500);
}
