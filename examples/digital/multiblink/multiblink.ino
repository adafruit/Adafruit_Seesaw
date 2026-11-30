/*
 * This example shows how to blink multiple pins at once on a seesaw.
 * pin 13 is attached to the LED on the samd11 xplained board
 */

#include "Adafruit_seesaw.h"

Adafruit_seesaw ss;

// On STM32C031, set firstPin to 5 to blink 5, 6, 7; pin 13 is reserved for SWD.
const uint8_t firstPin = 11;
uint32_t mask = 0b111UL << firstPin;

void setup() {
  Serial.begin(115200);
  
  if(!ss.begin()){
    Serial.println("ERROR!");
    while(1) delay(1);
  }
  else Serial.println("seesaw started");

  ss.pinModeBulk(mask, OUTPUT); //set pin modes
}

void loop() {
  ss.digitalWriteBulk(mask, HIGH);   //set pins
  delay(1000);                       // wait for a second
  ss.digitalWriteBulk(mask, LOW);   //clear pins
  delay(1000);  
}
