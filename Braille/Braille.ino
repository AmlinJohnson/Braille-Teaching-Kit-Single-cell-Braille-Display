
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);

// =================================
// BRAILLE SERVO CHANNEL MAPPING
// =================================

// First row
const int DOT1 = 15;  // Top left
const int DOT4 = 14;  // Top right

// Second row
const int DOT2 = 13;  // Middle left
const int DOT5 = 12;  // Middle right

// Third row
const int DOT3 = 2;   // Bottom left
const int DOT6 = 3;   // Bottom right

// =================================
// BUTTON CONNECTIONS
// =================================

const int NEXT_BUTTON = 7;
const int PREV_BUTTON = 8;
const int RESET_BUTTON = 9;

// =================================
// SERVO CALIBRATION
// =================================

const int DOWN = 0;
const int CENTER = 0;
const int UP = 120;

const int SERVO_MIN = 150;
const int SERVO_MAX = 600;

// =================================
// BRAILLE ALPHABET A-Z
// =================================

const byte alphabet[26] = {
  1,   // A
  3,   // B
  9,   // C
  25,  // D
  17,  // E
  11,  // F
  27,  // G
  19,  // H
  10,  // I
  26,  // J
  5,   // K
  7,   // L
  13,  // M
  29,  // N
  21,  // O
  15,  // P
  31,  // Q
  23,  // R
  14,  // S
  30,  // T
  37,  // U
  39,  // V
  58,  // W
  45,  // X
  61,  // Y
  53   // Z
};

int currentLetter = 0;

bool calibrated = false;
bool active = false;

// =================================
// SERVO FUNCTIONS
// =================================

void setServo(int channel, int angle) {
  angle = constrain(angle, 0, 180);

  int pulse = map(
    angle,
    0,
    180,
    SERVO_MIN,
    SERVO_MAX
  );

  pwm.setPWM(channel, 0, pulse);
}

void setDot(int channel, bool raised) {
  if (raised) {
    setServo(channel, UP);
  } else {
    setServo(channel, DOWN);
  }
}

void moveAllDown() {
  setServo(DOT1, CENTER);
  setServo(DOT4, CENTER);
  setServo(DOT2, CENTER);
  setServo(DOT5, CENTER);
  setServo(DOT3, CENTER);
  setServo(DOT6, CENTER);
}

// =================================
// DISPLAY BRAILLE LETTER
// =================================

void showLetter(byte pattern) {

  // Left column
  setDot(DOT1, pattern & (1 << 0));
  setDot(DOT2, pattern & (1 << 1));
  setDot(DOT3, pattern & (1 << 2));

  // Right column
  setDot(DOT4, pattern & (1 << 3));
  setDot(DOT5, pattern & (1 << 4));
  setDot(DOT6, pattern & (1 << 5));
}

void displayLetter() {
  showLetter(alphabet[currentLetter]);

  Serial.print("LETTER:");
  Serial.println(char('A' + currentLetter));
}

// =================================
// BUTTON RELEASE / DEBOUNCE
// =================================

void waitRelease(int button) {
  while (digitalRead(button) == LOW) {
    delay(10);
  }

  delay(40);
}

// =================================
// SETUP
// =================================

void setup() {

  Serial.begin(9600);

  pinMode(NEXT_BUTTON, INPUT_PULLUP);
  pinMode(PREV_BUTTON, INPUT_PULLUP);
  pinMode(RESET_BUTTON, INPUT_PULLUP);

  pwm.begin();
  pwm.setPWMFreq(50);

  delay(500);

  moveAllDown();

  Serial.println("READY");
}

// =================================
// MAIN LOOP
// =================================

void loop() {

  // RESET BUTTON
  if (digitalRead(RESET_BUTTON) == LOW) {

    delay(40);

    if (digitalRead(RESET_BUTTON) == LOW) {

      Serial.println("BUTTON:RESET");

      if (!calibrated) {

        moveAllDown();

        calibrated = true;
        active = false;

        Serial.println("RESET");
      }
      else {

        currentLetter = 0;
        active = true;

        displayLetter();
      }

      waitRelease(RESET_BUTTON);
    }
  }

  // NEXT BUTTON
  if (digitalRead(NEXT_BUTTON) == LOW) {

    delay(40);

    if (digitalRead(NEXT_BUTTON) == LOW) {

      Serial.println("BUTTON:NEXT");

      if (!calibrated) {
        moveAllDown();
        calibrated = true;
      }

      if (!active) {
        currentLetter = 0;
        active = true;
      }
      else {
        currentLetter++;

        if (currentLetter > 25) {
          currentLetter = 0;
        }
      }

      displayLetter();

      waitRelease(NEXT_BUTTON);
    }
  }

  // PREVIOUS BUTTON
  if (digitalRead(PREV_BUTTON) == LOW) {

    delay(40);

    if (digitalRead(PREV_BUTTON) == LOW) {

      Serial.println("BUTTON:PREVIOUS");

      if (!calibrated) {
        moveAllDown();
        calibrated = true;
      }

      if (!active) {
        currentLetter = 25;
        active = true;
      }
      else {
        currentLetter--;

        if (currentLetter < 0) {
          currentLetter = 25;
        }
      }

      displayLetter();

      waitRelease(PREV_BUTTON);
    }
  }
}
