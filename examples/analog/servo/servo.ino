// Connect the servo signal to a seesaw PWM pin. Pin 6 works on all three:
//   SAMD09:   5, 6, 7
//   STM32C011: 0-8, 11, 14
//   STM32C031: 0-8, 11, 15-17, 19-21
// Stock ATtiny GPIO breakouts use 8-bit PWM; this sweep uses 16-bit PWM.
// Use a separate servo supply and connect its ground to the breakout ground.
#include <Adafruit_seesaw.h>

Adafruit_seesaw ss;
const uint8_t servoPin = 6;

// These 16-bit duty values give roughly 1.2 to 1.8 ms pulses across the
// listed boards (50 Hz on STM32, about 46 Hz on SAMD09).
const int minDuty = 4000;
const int maxDuty = 5400;

void setup() {
  Serial.begin(115200);
  if (!ss.begin(SEESAW_ADDRESS, -1, false)) {
    Serial.print(F("seesaw not found. Check the I2C wiring and address.\n\r"));
    while (true) delay(10);
  }

  uint16_t pid;
  uint8_t year, month, day;
  ss.getProdDatecode(&pid, &year, &month, &day);
  Serial.print(F("seesaw PID "));
  Serial.print(pid);
  Serial.print(F(", firmware date "));
  Serial.print(2000 + year);
  Serial.print('/');
  Serial.print(month);
  Serial.print('/');
  Serial.print(day);
  Serial.print(F("\n\r"));

  ss.setPWMFreq(servoPin, 50);
}

void loop() {
  for (int duty = minDuty; duty <= maxDuty; duty += 20) {
    ss.analogWrite(servoPin, duty, 16);
    delay(20);
  }
  for (int duty = maxDuty; duty >= minDuty; duty -= 20) {
    ss.analogWrite(servoPin, duty, 16);
    delay(20);
  }
}
