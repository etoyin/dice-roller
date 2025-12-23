/*
  Arduino Electronic Dice Roller
  Button on Pin 2 connects to GND.
  LEDs on Pins 3-9 arranged in standard die pattern.
*/

// Define the LED pins
const int ledPins[7] = {3, 4, 5, 6, 7, 8, 9};
const int buttonPin = 2;

// Map which LEDs should light up for numbers 1-6
// 1 = ON, 0 = OFF
// Order matches ledPins: {3, 4, 5, 6, 7, 8, 9} -> {TL, TR, ML, MR, BL, BR, Center}
const byte dicePatterns[7][7] = {
  {0, 0, 0, 0, 0, 0, 0}, // 0 (Not used)
  {0, 0, 0, 0, 0, 0, 1}, // 1: Center only
  {1, 0, 0, 0, 0, 1, 0}, // 2: Top-Left + Bottom-Right
  {1, 0, 0, 0, 0, 1, 1}, // 3: TL + BR + Center
  {1, 1, 0, 0, 1, 1, 0}, // 4: Four corners
  {1, 1, 0, 0, 1, 1, 1}, // 5: Four corners + Center
  {1, 1, 1, 1, 1, 1, 0}  // 6: All sides (no center)
};

void setup() {
  // Set up LED pins as outputs
  for (int i = 0; i < 7; i++) {
    pinMode(ledPins[i], OUTPUT);
  }

  // Set up button pin (Internal Pull-up keeps it HIGH when not pressed)
  pinMode(buttonPin, INPUT_PULLUP);

  // Initialize random seed using floating analog pin noise
  randomSeed(analogRead(0));
  
  // Flash all LEDs once to show it's ready
  showPattern(6);
  delay(500);
  clearLeds();
}

void loop() {
  // Check if button is pressed (LOW because it connects to GND)
  if (digitalRead(buttonPin) == LOW) {
    rollDice();
  }
}

void rollDice() {
  int result = 0;
  int rollTime = 20; // Speed of animation

  // Animation: Cycle random numbers quickly to simulate "rolling"
  for (int i = 0; i < 15; i++) {
    result = random(1, 7); // Generate 1 to 6
    showPattern(result);
    delay(rollTime);
    rollTime += 10; // Slow down gradually
  }

  // Final Result
  result = random(1, 7);
  showPattern(result);
}

void showPattern(int num) {
  for (int i = 0; i < 7; i++) {
    // Check the pattern array and write HIGH or LOW
    int state = dicePatterns[num][i]; 
    digitalWrite(ledPins[i], state);
  }
}

void clearLeds() {
  for (int i = 0; i < 7; i++) {
    digitalWrite(ledPins[i], LOW);
  }
}