// SOUFIAN 94161 P3 
// 8-4-2026
// Het programma maakt gebruikt van een bewegende joystick met een LCD waarin jij kan zien welke inputs gebruikt worden en op het ander scherm wordt SOUFIAN 94161 gedisplayed

#include <Arduino_LED_Matrix.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ========================= 
// Objects
// =========================
ArduinoLEDMatrix matrix;
LiquidCrystal_I2C lcd(0x27, 16, 2);

// =========================
// Joystick pins
// =========================
const int joyX = A0;
const int joyY = A1;
const int joySW = 2;

// =========================
// Variables
// =========================
int valX, valY;
int keyW, keyA, keyS, keyD;

// =========================
// FRAMES: Letters S O U F I A N - 9 4 1 6 1
// =========================

// Frame S
uint8_t FRAME_S[8][12] = {
  {0,0,0,1,1,1,1,1,0,0,0,0},
  {0,0,1,0,0,0,0,0,1,0,0,0},
  {0,0,1,0,0,0,0,0,0,0,0,0},
  {0,0,0,1,1,1,1,0,0,0,0,0},
  {0,0,0,0,0,0,0,1,0,0,0,0},
  {0,0,0,0,0,0,0,1,0,0,0,0},
  {0,0,1,1,1,1,1,0,0,0,0,0},
  {0,0,0,0,0,0,0,0,0,0,0,0}
};

// Frame O
uint8_t FRAME_O[8][12] = {
  {0,0,0,1,1,1,1,1,0,0,0,0},
  {0,0,1,0,0,0,0,0,1,0,0,0},
  {0,0,1,0,0,0,0,0,1,0,0,0},
  {0,0,1,0,0,0,0,0,1,0,0,0},
  {0,0,1,0,0,0,0,0,1,0,0,0},
  {0,0,1,0,0,0,0,0,1,0,0,0},
  {0,0,0,1,1,1,1,1,0,0,0,0},
  {0,0,0,0,0,0,0,0,0,0,0,0}
};

// Frame U
uint8_t FRAME_U[8][12] = {
  {0,0,1,0,0,0,0,0,1,0,0,0},
  {0,0,1,0,0,0,0,0,1,0,0,0},
  {0,0,1,0,0,0,0,0,1,0,0,0},
  {0,0,1,0,0,0,0,0,1,0,0,0},
  {0,0,1,0,0,0,0,0,1,0,0,0},
  {0,0,1,0,0,0,0,0,1,0,0,0},
  {0,0,0,1,1,1,1,1,0,0,0,0},
  {0,0,0,0,0,0,0,0,0,0,0,0}
};

// Frame F
uint8_t FRAME_F[8][12] = {
  {0,0,1,1,1,1,1,1,1,0,0,0},
  {0,0,1,0,0,0,0,0,0,0,0,0},
  {0,0,1,0,0,0,0,0,0,0,0,0},
  {0,0,1,1,1,1,1,0,0,0,0,0},
  {0,0,1,0,0,0,0,0,0,0,0,0},
  {0,0,1,0,0,0,0,0,0,0,0,0},
  {0,0,1,0,0,0,0,0,0,0,0,0},
  {0,0,0,0,0,0,0,0,0,0,0,0}
};

// Frame I
uint8_t FRAME_I[8][12] = {
  {0,0,1,1,1,1,1,1,1,0,0,0},
  {0,0,0,0,0,1,0,0,0,0,0,0},
  {0,0,0,0,0,1,0,0,0,0,0,0},
  {0,0,0,0,0,1,0,0,0,0,0,0},
  {0,0,0,0,0,1,0,0,0,0,0,0},
  {0,0,0,0,0,1,0,0,0,0,0,0},
  {0,0,1,1,1,1,1,1,1,0,0,0},
  {0,0,0,0,0,0,0,0,0,0,0,0}
};

// Frame A
uint8_t FRAME_A[8][12] = {
  {0,0,0,1,1,1,1,1,0,0,0,0},
  {0,0,1,0,0,0,0,0,1,0,0,0},
  {0,0,1,0,0,0,0,0,1,0,0,0},
  {0,0,1,1,1,1,1,1,1,0,0,0},
  {0,0,1,0,0,0,0,0,1,0,0,0},
  {0,0,1,0,0,0,0,0,1,0,0,0},
  {0,0,1,0,0,0,0,0,1,0,0,0},
  {0,0,0,0,0,0,0,0,0,0,0,0}
};

// Frame N
uint8_t FRAME_N[8][12] = {
  {0,0,1,0,0,0,0,0,1,0,0,0},
  {0,0,1,1,0,0,0,0,1,0,0,0},
  {0,0,1,0,1,0,0,0,1,0,0,0},
  {0,0,1,0,0,1,0,0,1,0,0,0},
  {0,0,1,0,0,0,1,0,1,0,0,0},
  {0,0,1,0,0,0,0,1,1,0,0,0},
  {0,0,1,0,0,0,0,0,1,0,0,0},
  {0,0,0,0,0,0,0,0,0,0,0,0}
};

// Dash
uint8_t FRAME_DASH[8][12] = {
  {0,0,0,0,0,0,0,0,0,0,0,0},
  {0,0,0,0,0,0,0,0,0,0,0,0},
  {0,0,0,0,0,0,0,0,0,0,0,0},
  {0,0,0,1,1,1,1,1,0,0,0,0},
  {0,0,0,0,0,0,0,0,0,0,0,0},
  {0,0,0,0,0,0,0,0,0,0,0,0},
  {0,0,0,0,0,0,0,0,0,0,0,0},
  {0,0,0,0,0,0,0,0,0,0,0,0}
};

// Numbers (reuse your 9 4 1 6 1 frames from above)
uint8_t FRAME_9[8][12] = {/* same as before */};
uint8_t FRAME_4[8][12] = {/* same as before */};
uint8_t FRAME_1[8][12] = {/* same as before */};
uint8_t FRAME_6[8][12] = {/* same as before */};

// =========================
// SETUP
// =========================
void setup() {
  Serial.begin(9600);
  pinMode(joySW, INPUT_PULLUP);

  matrix.begin();
  lcd.init();
  lcd.backlight();
  lcd.clear();

  delay(2000);
}

// =========================
// LOOP
// =========================
void loop() {
  showFrames();
  readJoystick();
  showLCD();
}

// =========================
// LED MATRIX ANIMATION
// =========================
void showFrames() {
  static int i = 0;
  static unsigned long t = 0;

  if (millis() - t < 250) return;
  t = millis();

  switch(i){
    case 0: matrix.renderBitmap(FRAME_S,8,12); break;
    case 1: matrix.renderBitmap(FRAME_O,8,12); break;
    case 2: matrix.renderBitmap(FRAME_U,8,12); break;
    case 3: matrix.renderBitmap(FRAME_F,8,12); break;
    case 4: matrix.renderBitmap(FRAME_I,8,12); break;
    case 5: matrix.renderBitmap(FRAME_A,8,12); break;
    case 6: matrix.renderBitmap(FRAME_N,8,12); break;
    case 7: matrix.renderBitmap(FRAME_DASH,8,12); break;
    case 8: matrix.renderBitmap(FRAME_9,8,12); break;
    case 9: matrix.renderBitmap(FRAME_4,8,12); break;
    case 10: matrix.renderBitmap(FRAME_1,8,12); break;
    case 11: matrix.renderBitmap(FRAME_6,8,12); break;
    case 12: matrix.renderBitmap(FRAME_1,8,12); break;
  }

  i++;
  if(i > 12) i = 0;
}

// =========================
// JOYSTICK
// =========================
void readJoystick() {
  valX = analogRead(joyX);
  valY = analogRead(joyY);

  keyA = map(valX, 0, 500, 0, 100);
  keyD = map(valX, 505, 1023, 100, 0);
  keyW = map(valY, 0, 525, 0, 100);
  keyS = map(valY, 530, 1023, 100, 0);

  keyA = constrain(keyA, 0, 100);
  keyD = constrain(keyD, 0, 100);
  keyW = constrain(keyW, 0, 100);
  keyS = constrain(keyS, 0, 100);
}

// =========================
// LCD
// =========================
void showLCD() {
  String direction = "CENTER";
  int percentage = 0;

  if (keyW <= 95) { direction = "UP"; percentage = 100 - keyW; }
  else if (keyS <= 95) { direction = "DOWN"; percentage = 100 - keyS; }
  else if (keyA <= 95) { direction = "LEFT"; percentage = 100 - keyA; }
  else if (keyD <= 95) { direction = "RIGHT"; percentage = 100 - keyD; }

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print(direction);
  lcd.setCursor(0,1);
  lcd.print(percentage);
  lcd.print("%");

  delay(150);
}