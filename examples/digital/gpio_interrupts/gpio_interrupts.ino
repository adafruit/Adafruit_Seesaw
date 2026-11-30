/*
 * This example shows how set GPIO interrupts on a seesaw.
 */

#include "Adafruit_seesaw.h"

// Wire seesaw INT (8 on SAMD09, INT on STM32C031) to Arduino pin 3.
// Pull INT up to the breakout's 3.3V with 10k, not to the host's 5V.
#define INT_PIN 3

// Tap seesaw pin 11 to GND to trigger an interrupt.
#define SCAN_PIN 11

Adafruit_seesaw ss;

uint32_t mask = ((uint32_t)0b1 << SCAN_PIN);

void setup() {
  Serial.begin(115200);
  
  while (!Serial) delay(10);   // wait until serial port is opened
  
  if(!ss.begin()){
    Serial.println(F("seesaw not found!"));
    while(1) delay(10);
  }
  
  Serial.println(F("seesaw started OK!"));

  pinMode(INT_PIN, INPUT);
  ss.pinModeBulk(mask, INPUT_PULLUP);
  ss.setGPIOInterrupts(mask, 1);
}

void loop() {
  if(!digitalRead(INT_PIN)){
    Serial.print(F("Interrupt fired! pin state: "));
    Serial.println(ss.digitalRead(SCAN_PIN));
  }
}
