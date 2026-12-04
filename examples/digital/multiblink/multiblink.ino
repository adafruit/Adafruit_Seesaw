/*
 * This example shows how to blink multiple pins at once on a seesaw.
 * pin 13 is attached to the LED on the samd11 xplained board
 */

#include "Adafruit_seesaw.h"

Adafruit_seesaw ss;

uint32_t mask;

void setup() {
  Serial.begin(115200);
  
  if(!ss.begin()){
    Serial.println("ERROR!");
    while(1) delay(1);
  }
  else Serial.println("seesaw started");

  uint16_t productID = ss.getVersion() >> 16;
  uint8_t firstPin = 11;
  if (productID == 6539 || productID == 6540) { // STM32C011 or STM32C031 breakout
    firstPin = 5;
  }
  mask = 0b111UL << firstPin;
  Serial.print(F("Blinking seesaw pins "));
  Serial.print(firstPin);
  Serial.print(F(" through "));
  Serial.print(firstPin + 2);
  Serial.print(F(".\n\r"));
  ss.pinModeBulk(mask, OUTPUT);
}

void loop() {
  ss.digitalWriteBulk(mask, HIGH);   //set pins
  delay(1000);                       // wait for a second
  ss.digitalWriteBulk(mask, LOW);   //clear pins
  delay(1000);  
}
