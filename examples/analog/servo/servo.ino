// Connect the servo signal to a seesaw PWM pin. Pin 6 works on all three:
//   SAMD09:   5, 6, 7
//   STM32C011: 0-8, 11, 14
//   STM32C031: 0-8, 11, 15-17, 19-21
// Stock ATtiny GPIO breakouts use 8-bit PWM; this sweep uses 16-bit PWM.
// Use a separate servo supply and connect its ground to the breakout ground.
#include <Adafruit_seesaw.h>

Adafruit_seesaw ss;
const uint8_t servoPin = 6;

// For a 50 Hz request, use 20000 us on STM32 or 21845 us on SAMD09.
const uint16_t pwmPeriodUs = 20000;
const int minPulseUs = 500;
const int maxPulseUs = 2500;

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

void writePulse(uint16_t pulseUs) {
  // Round the fraction of the PWM period to the nearest 16-bit duty value.
  uint16_t duty = (pulseUs * 65535UL + pwmPeriodUs / 2) / pwmPeriodUs;
  ss.analogWrite(servoPin, duty, 16);
}

void loop() {
  for (int pulseUs = minPulseUs; pulseUs <= maxPulseUs; pulseUs += 10) {
    writePulse(pulseUs);
    delay(20);
  }
  for (int pulseUs = maxPulseUs; pulseUs >= minPulseUs; pulseUs -= 10) {
    writePulse(pulseUs);
    delay(20);
  }
}
