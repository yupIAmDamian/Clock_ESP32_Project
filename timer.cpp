#include "timer.h"

//From left to right
//displays: 1,2,3,4
//Pins    : 4,13 ,14, 18


//Segments: a,b,c,d,e,f,g
//Pins    : 22,23,26,25 ,33, 21,19


// Pin definitions
const int displaysPins[4] = { 4, 13, 14, 18 };     // Common cathodes, left→right
const int segmentsPins[7] = { 22, 23, 26, 25, 33, 21, 19 }; // a→g

// 0–9 segment bitmaps (gfedcba)
const uint8_t digitPatterns[10] = {
  0b00111111, // 0
  0b00000110, // 1
  0b01011011, // 2
  0b01001111, // 3
  0b01100110, // 4
  0b01101101, // 5
  0b01111101, // 6
  0b00000111, // 7
  0b01111111, // 8
  0b01101111  // 9
};

int digits[4] = {0, 0, 0, 0};   // thousands, hundreds, tens, ones

void pinSetup() {
  // Setup segment pins
  for (int s = 0; s < 7; s++) {
    pinMode(segmentsPins[s], OUTPUT);
    digitalWrite(segmentsPins[s], LOW);  // off
  }
  // Setup digit pins
  for (int d = 0; d < 4; d++) {
    pinMode(displaysPins[d], OUTPUT);
    digitalWrite(displaysPins[d], HIGH); // disabled (HIGH = off)
  }
}

void changeTime(int hours, int minutes) {
  int digits[4];
  digits[0] = hours / 10;
  digits[1] = hours % 10;
  digits[2] = minutes / 10;
  digits[3] = minutes % 10;
  for (int d = 0; d < 4; d++) {
    for (int x = 0; x < 4; x++) {
      digitalWrite(displaysPins[x], HIGH);
    }

    uint8_t p = digitPatterns[ digits[d] ];
    for (int s = 0; s < 7; s++) {
      bool on = p & (1 << s);
      digitalWrite(segmentsPins[s], on ? HIGH : LOW);
    }

    digitalWrite(displaysPins[d], LOW);

    delayMicroseconds(800);
  }
}
