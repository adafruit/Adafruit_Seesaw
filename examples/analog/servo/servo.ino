// Connect the breakout to I2C and the servo signal to seesaw pin 6.
// Power the servo from a separate servo supply and connect the grounds.
// Start with the horn unloaded. Open Serial Monitor at 115200 baud.
#include <Adafruit_seesaw.h>

const uint8_t servoPin = 6;  // Choose a header pin from your breakout's row below.
const uint16_t servoHz = 50;

// Stock GPIO breakouts: bit N marks header pin N with 16-bit PWM duty control.
// C011 pin 15 and C031 pin 31 also do PWM, but go to the onboard LEDs.
struct Breakout {
  uint16_t productID;
  uint32_t pinMask;
  uint16_t periodUs;
};
const Breakout breakouts[] = {
  // PID   Pin mask      Period (us)   Breakout: 16-bit PWM header pins
  {3657, 0x000000E0UL, 21845}, // SAMD09: 5, 6, 7
  {5233, 0,                0}, // ATtiny817: none (stock PWM is 8-bit)
  {5681, 0,                0}, // ATtiny816: none (stock PWM is 8-bit)
  {5690, 0,                0}, // ATtiny1616: none (stock PWM is 8-bit)
  {6539, 0x000049FFUL, 20000}, // STM32C011: 0-8, 11, 14
  {6540, 0x003B89FFUL, 20000}, // STM32C031: 0-8, 11, 15-17, 19-21
};
// SAMD09 rounds 50 Hz to about 45.8 Hz (48 MHz / 16 / 65536).
// Use its actual period above so a 1500 us pulse still lasts 1500 us.
// Custom ATtiny 16-bit firmware uses 6-8 on the 817 or 4-6 on the 816/1616
// (pin 6 must be free of INT on the 816/1616). This example uses stock firmware.

Adafruit_seesaw ss;
uint16_t periodUs;

void setup() {
  Serial.begin(115200);
  while (!Serial) {  // Wait for Serial Monitor; remove to run without USB.
    delay(10);
  }
  delay(250);

  Serial.print(F("Adafruit seesaw servo\n\r"));

  if (!ss.begin(SEESAW_ADDRESS, -1, false)) { // Identify without resetting other outputs.
    halt(F("No seesaw found. Check the wiring and I2C address."));
  }
  uint16_t productID;
  uint8_t year, month, day;
  ss.getProdDatecode(&productID, &year, &month, &day);
  Serial.print(F("Product ID: "));
  Serial.print(productID);
  Serial.print(F("\n\r"));
  const Breakout *board = nullptr;
  for (const Breakout &entry : breakouts) {
    if (entry.productID == productID) {
      board = &entry;
      break;
    }
  }
  if (!board) halt(F("Unknown breakout. No PWM started."));
  if (!board->pinMask) halt(F("No 16-bit PWM pins on this stock breakout."));

  Serial.print(F("16-bit PWM header pins:"));
  bool pinFound = false;
  for (uint8_t pin = 0; pin < 32; pin++) {
    if (board->pinMask & (1UL << pin)) {
      Serial.print(' ');
      Serial.print(pin);
      if (pin == servoPin) pinFound = true;
    }
  }
  Serial.print(F("\n\r"));
  if (!pinFound) halt(F("Choose a listed servoPin. No PWM started."));

  periodUs = board->periodUs;
  ss.setPWMFreq(servoPin, servoHz);  // Other outputs sharing the timer change frequency too.
  writePulse(1500);  // Start at center before moving to either side.
  delay(1000);
}

void loop() {
  writePulse(1250);
  delay(1000);
  writePulse(1750);
  delay(1000);
  writePulse(1500);
  delay(1000);
}

void writePulse(uint16_t pulseUs) {
  // Scale the high time to a fraction of the full PWM period, rounding to nearest.
  uint16_t duty = (pulseUs * 65535UL + periodUs / 2) / periodUs;
  ss.analogWrite(servoPin, duty, 16);
  Serial.print(pulseUs);
  Serial.print(F(" us\n\r"));
}

void halt(const __FlashStringHelper *message) {
  Serial.print(message);
  Serial.print(F("\n\r"));
  while (true) delay(10);
}
