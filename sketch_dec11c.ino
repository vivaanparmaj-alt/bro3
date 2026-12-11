
#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>

hd44780_I2Cexp lcd;

int playerX = 7;
int playerY = 0;

int appleX = 3;
int appleY = 1;

int score = 0;

void setup() {
  pinMode(2, INPUT_PULLUP);

  lcd.begin(16, 2);
  lcd.backlight();

  lcd.setCursor(2, 0);
  lcd.print("APPLE GAME!");
  delay(1500);

  lcd.clear();
  drawGame();
}

void drawGame() {
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Score:");
  lcd.print(score);

  lcd.setCursor(appleX, appleY);
  lcd.print("@");

  lcd.setCursor(playerX, playerY);
  lcd.print("*");
}

void loop() {
  int x = analogRead(A0);
  int y = analogRead(A1);

  bool moved = false;

  // Horizontal movement
  if (x < 300 && playerX < 15) {
    playerX++;
    moved = true;
  }
  else if (x > 700 && playerX > 0) {
    playerX--;
    moved = true;
  }

  // Vertical movement
  if (y < 300 && playerY > 0) {
    playerY--;
    moved = true;
  }
  else if (y > 700 && playerY < 1) {
    playerY++;
    moved = true;
  }

  if (moved) {
    if (playerX == appleX && playerY == appleY) {
      score++;

      appleX = (appleX + 7) % 16;
      appleY = 1 - appleY;
    }

    drawGame();
    delay(250);
  }
}