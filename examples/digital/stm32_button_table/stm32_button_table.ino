// Upload to the host Arduino. Connect a C011 or C031 seesaw over STEMMA QT.
// Wire each button between a listed pin and GND. No external pull-ups needed.
#include <Adafruit_seesaw.h>

#define SEESAW_I2C_ADDRESS 0x49  // Change if your breakout uses another address.
#define C011_PRODUCT_ID 6539
#define C031_PRODUCT_ID 6540

Adafruit_seesaw ss;

struct ButtonPin {
  uint8_t number;       // seesaw pin number
  const char label[5];  // name printed on the breakout
};

// Button-capable header pins with the default firmware. Skip the onboard LED,
// I2C, SWD and reset. On C031, also skip INT (PC14) and ADDR (PB8 and PC6).
const ButtonPin c011Pins[] = {
  {0, "PA0"}, {1, "PA1"}, {2, "PA2"}, {3, "PA3"}, {4, "PA4"}, {5, "PA5"},
  {6, "PA6"}, {7, "PA7"}, {8, "PA8"}, {11, "PA11"}, {12, "PA12"}, {14, "PC14"}
};
const ButtonPin c031Pins[] = {
  {0, "PA0"}, {1, "PA1"}, {2, "PA2"}, {3, "PA3"}, {4, "PA4"}, {5, "PA5"},
  {6, "PA6"}, {7, "PA7"}, {8, "PA8"}, {11, "PA11"}, {12, "PA12"}, {15, "PA15"},
  {16, "PB0"}, {17, "PB1"}, {19, "PB3"}, {20, "PB4"}, {21, "PB5"}
};
const ButtonPin *pins;
uint8_t pinCount;
uint8_t row = 0;

void setup() {
  Serial.begin(115200);
  while (!Serial) {  // Wait for Serial Monitor on native USB boards.
    delay(10);       // Remove this loop to run without a USB connection.
  }
  delay(250);

  Serial.print(F("Adafruit STM32 seesaw button table\n\r"));

  if (!ss.begin(SEESAW_I2C_ADDRESS)) {
    Serial.print(F("No seesaw found. Check the QT cable and I2C address.\n\r"));
    while (true) delay(10);
  }
  uint16_t productID;
  uint8_t year, month, day;
  ss.getProdDatecode(&productID, &year, &month, &day);
  if (productID == C011_PRODUCT_ID) {
    pins = c011Pins;
    pinCount = sizeof(c011Pins) / sizeof(c011Pins[0]);
  } else if (productID == C031_PRODUCT_ID) {
    pins = c031Pins;
    pinCount = sizeof(c031Pins) / sizeof(c031Pins[0]);
  } else {
    Serial.print(F("Use a C011 or C031 breakout with the default seesaw firmware.\n\r"));
    while (true) delay(10);
  }
  for (uint8_t i = 0; i < pinCount; i++) {
    ss.pinMode(pins[i].number, INPUT_PULLUP);
  }
  Serial.print(F("Press a button: X = grounded, . = released.\n\r"));
}

void loop() {
  if (row == 0) {  // Repeat the headings as the table scrolls.
    for (uint8_t i = 0; i < pinCount; i++) {
      Serial.print(pins[i].label);
      Serial.print('\t');
    }
    Serial.print(F("\n\r"));
  }
  for (uint8_t i = 0; i < pinCount; i++) {
    if (ss.digitalRead(pins[i].number) == LOW) {
      Serial.print('X');
    } else {
      Serial.print('.');
    }
    Serial.print('\t');
  }
  Serial.print(F("\n\r"));
  row++;
  if (row == 16) row = 0;
  delay(100);
}
