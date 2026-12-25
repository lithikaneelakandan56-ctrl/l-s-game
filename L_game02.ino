#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Preferences.h>

Preferences prefs;
Adafruit_SSD1306 display(128, 64, &Wire, -1);

const int VRX = 34, VRY = 35, SW = 32;

// ---------- common ----------
void waitForButton() {
  while (digitalRead(SW) == LOW) delay(10);
  delay(50);
  while (digitalRead(SW) == HIGH) delay(10);
  delay(50);
  while (digitalRead(SW) == LOW) delay(10);
}

void showResult(const char *title, const String &line) {
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(10, 12);
  display.print(title);
  display.setTextSize(1);
  display.setCursor(4, 40);
  display.print(line);
  display.setCursor(10, 52);
  display.print("Press joystick");
  display.display();
  delay(500);
  waitForButton();
}

int saveBest(const char *key, int score) {
  int best = prefs.getInt(key, 0);
  if (score > best) {
    best = score;
    prefs.putInt(key, best);
  }
  return best;
}

// Returns true if the button is held for 1 second during a game
unsigned long holdStart = 0;

bool quitHeld() {
  if (digitalRead(SW) == HIGH) {
    holdStart = 0;
    return false;
  }
  if (holdStart == 0) holdStart = millis();
  if (millis() - holdStart < 1000) return false;

  while (digitalRead(SW) == LOW) delay(10);   // wait for release
  delay(50);
  holdStart = 0;
  return true;
}

// ---------- start screen ----------
void startScreen() {
  while (digitalRead(SW) == HIGH) {
    display.clearDisplay();
    display.setTextSize(2);
    display.setCursor(16, 12);
    display.print("L's GAME");
    display.setTextSize(1);
    if ((millis() / 500) % 2 == 0) {
      display.setCursor(37, 44);
      display.print("> START <");
    }
    display.display();
    delay(20);
  }
  while (digitalRead(SW) == LOW) delay(10);
  delay(50);
}

// ---------- snake ----------
const int CELL = 4, COLS = 32, ROWS = 16;
const int MAX_LEN = COLS * ROWS;
int sx[MAX_LEN], sy[MAX_LEN];
int len, foodX, foodY;

bool onSnake(int x, int y, int count) {
  for (int i = 0; i < count; i++)
    if (sx[i] == x && sy[i] == y) return true;
  return false;
}

void placeFood() {
  do {
    foodX = random(COLS);
    foodY = random(ROWS);
  } while (onSnake(foodX, foodY, len));
}

void playSnake() {
  len = 3;
  int score = 0;
  for (int i = 0; i < len; i++) {
    sx[i] = 10 - i;
    sy[i] = 8;
  }
  int dx = 1, dy = 0, nextDx = 1, nextDy = 0;
  placeFood();
  unsigned long lastMove = millis();

  while (true) {
    if (quitHeld()) return;
    int jx = analogRead(VRX);
    int jy = analogRead(VRY);
    if (jx < 1000 && dx == 0)      { nextDx = -1; nextDy = 0; }
    else if (jx > 3000 && dx == 0) { nextDx = 1;  nextDy = 0; }
    else if (jy < 1000 && dy == 0) { nextDx = 0;  nextDy = -1; }
    else if (jy > 3000 && dy == 0) { nextDx = 0;  nextDy = 1; }

    if (millis() - lastMove < (unsigned long)max(70, 180 - score * 5)) {
      delay(5);
      continue;
    }
    lastMove = millis();

    dx = nextDx;
    dy = nextDy;
    int x = sx[0] + dx;
    int y = sy[0] + dy;
    bool eating = (x == foodX && y == foodY);

    if (x < 0 || x >= COLS || y < 0 || y >= ROWS ||
        onSnake(x, y, eating ? len : len - 1)) break;

    if (eating) {
      len++;
      score++;
    }
    for (int i = len - 1; i > 0; i--) {
      sx[i] = sx[i - 1];
      sy[i] = sy[i - 1];
    }
    sx[0] = x;
    sy[0] = y;

    if (len == MAX_LEN) break;
    if (eating) placeFood();

    display.clearDisplay();
    for (int i = 0; i < len; i++)
      display.fillRect(sx[i] * CELL, sy[i] * CELL, 3, 3, SSD1306_WHITE);
    display.drawRect(foodX * CELL, foodY * CELL, 4, 4, SSD1306_WHITE);
    display.display();
  }
  int best = saveBest("snake", score);
  showResult("GAME OVER", "Score " + String(score) + " Best " + String(best));
}

// ---------- pong ----------
void playPong() {
  const int PH = 14;
  float player = 25, cpu = 25;
  float bx = 63, by = 31, vx = 2, vy = 1;
  int you = 0, comp = 0;

  while (you < 5 && comp < 5) {
    if (quitHeld()) return;
    int jy = analogRead(VRY);
    if (jy < 1000) player -= 3;
    if (jy > 3000) player += 3;
    player = constrain(player, 0, 64 - PH);

    if (by > cpu + PH / 2 + 2) cpu += 1.2;
    else if (by < cpu + PH / 2 - 2) cpu -= 1.2;
    cpu = constrain(cpu, 0, 64 - PH);

    bx += vx;
    by += vy;
    if (by <= 0)  { by = 0;  vy = -vy; }
    if (by >= 62) { by = 62; vy = -vy; }

    if (vx < 0 && bx <= 5 && bx >= 1 && by + 2 >= player && by <= player + PH) {
      vx = -vx;
      vy = (by - (player + PH / 2)) / 4;
    }
    if (vx > 0 && bx >= 121 && bx <= 125 && by + 2 >= cpu && by <= cpu + PH) {
      vx = -vx;
      vy = (by - (cpu + PH / 2)) / 4;
    }

    bool point = false;
    if (bx < 0)   { comp++; point = true; }
    if (bx > 126) { you++;  point = true; }
    if (point) {
      bx = 63;
      by = 31;
      vx = -vx;
      vy = random(2) ? 1 : -1;
      delay(600);
    }

    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(45, 0);
    display.print(you);
    display.setCursor(78, 0);
    display.print(comp);
    display.fillRect(2, (int)player, 3, PH, SSD1306_WHITE);
    display.fillRect(123, (int)cpu, 3, PH, SSD1306_WHITE);
    display.fillRect((int)bx, (int)by, 2, 2, SSD1306_WHITE);
    display.display();
    delay(5);
  }
  showResult(you == 5 ? "YOU WIN!" : "YOU LOSE", String(you) + " - " + String(comp));
}

// ---------- car dodge ----------
void drawCar(int lane, int y) {
  int x = 39 + lane * 20;
  display.fillRect(x + 2, y, 6, 12, SSD1306_WHITE);
  display.fillRect(x, y + 1, 2, 3, SSD1306_WHITE);
  display.fillRect(x + 8, y + 1, 2, 3, SSD1306_WHITE);
  display.fillRect(x, y + 8, 2, 3, SSD1306_WHITE);
  display.fillRect(x + 8, y + 8, 2, 3, SSD1306_WHITE);
}

void playCar() {
  int lane = 1, score = 0;
  float ey[2] = {-12, -52};
  int el[2] = {(int)random(3), (int)random(3)};
  bool stickHeld = false;
  bool crashed = false;
  int road = 0;

  while (!crashed) {
    if (quitHeld()) return;
    int jx = analogRead(VRX);
    if (!stickHeld) {
      if (jx < 1000 && lane > 0) lane--;
      if (jx > 3000 && lane < 2) lane++;
    }
    stickHeld = (jx < 1000 || jx > 3000);

    float speed = min(4.0, 1.5 + score * 0.08);
    for (int i = 0; i < 2; i++) {
      ey[i] += speed;
      if (ey[i] > 64) {
        ey[i] -= 80;
        el[i] = random(3);
        score++;
      }
      if (el[i] == lane && ey[i] + 12 >= 50 && ey[i] <= 62) crashed = true;
    }
    road = (road + 2) % 16;

    display.clearDisplay();
    display.drawFastVLine(33, 0, 64, SSD1306_WHITE);
    display.drawFastVLine(94, 0, 64, SSD1306_WHITE);
    for (int y = road - 16; y < 64; y += 16) {
      display.drawFastVLine(53, y, 6, SSD1306_WHITE);
      display.drawFastVLine(73, y, 6, SSD1306_WHITE);
    }
    drawCar(lane, 50);
    for (int i = 0; i < 2; i++) drawCar(el[i], (int)ey[i]);
    display.setTextSize(1);
    display.setCursor(100, 0);
    display.print(score);
    display.display();
    delay(10);
  }
  delay(600);
  int best = saveBest("car", score);
  showResult("CRASH!", "Score " + String(score) + " Best " + String(best));
}

// ---------- brick breaker ----------
void playBrick() {
  const int PW = 24;
  bool brick[4][8];
  for (int r = 0; r < 4; r++)
    for (int c = 0; c < 8; c++) brick[r][c] = true;

  float px = 52, bx = 63, by = 50, vx = 1, vy = -1.5;
  int score = 0, lives = 3;

  while (lives > 0 && score < 32) {
    if (quitHeld()) return;
    int jx = analogRead(VRX);
    if (jx < 1000) px -= 4;
    if (jx > 3000) px += 4;
    px = constrain(px, 0, 128 - PW);

    bx += vx;
    by += vy;
    if (bx <= 0)   { bx = 0;   vx = -vx; }
    if (bx >= 126) { bx = 126; vx = -vx; }
    if (by <= 0)   { by = 0;   vy = -vy; }

    int col = ((int)bx + 1) / 16;
    int row = ((int)by + 1 - 8) / 6;
    if (by + 1 >= 8 && row < 4 && col < 8 && brick[row][col]) {
      brick[row][col] = false;
      score++;
      vy = -vy;
    }

    if (vy > 0 && by >= 58 && by <= 61 && bx + 2 >= px && bx <= px + PW) {
      vy = -vy;
      vx = (bx + 1 - (px + PW / 2)) / 6;
    }

    if (by > 64) {
      lives--;
      bx = px + PW / 2;
      by = 50;
      vx = random(2) ? 1 : -1;
      vy = -1.5;
      delay(700);
    }

    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.print("Score ");
    display.print(score);
    display.setCursor(86, 0);
    display.print("Life ");
    display.print(lives);
    for (int r = 0; r < 4; r++)
      for (int c = 0; c < 8; c++)
        if (brick[r][c])
          display.fillRect(c * 16 + 1, 8 + r * 6, 14, 4, SSD1306_WHITE);
    display.fillRect((int)px, 60, PW, 3, SSD1306_WHITE);
    display.fillRect((int)bx, (int)by, 2, 2, SSD1306_WHITE);
    display.display();
    delay(5);
  }
  int best = saveBest("brick", score);
  showResult(score == 32 ? "YOU WIN!" : "GAME OVER",
             "Score " + String(score) + " Best " + String(best));
}

// ---------- game menu ----------
int choice = 0;
bool menuHeld = false;
const char *names[4] = {"Snake", "Pong", "Car Dodge", "Brick Breaker"};

void setup() {
  Serial.begin(115200);
  pinMode(SW, INPUT_PULLUP);
  prefs.begin("console", false);
  Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found");
    while (true) delay(100);
  }
  display.setTextColor(SSD1306_WHITE);
  startScreen();
}

void loop() {
  int jy = analogRead(VRY);
  if (!menuHeld) {
    if (jy < 1000) choice = (choice + 3) % 4;
    if (jy > 3000) choice = (choice + 1) % 4;
  }
  menuHeld = (jy < 1000 || jy > 3000);

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(31, 0);
  display.print("PICK A GAME");
  for (int i = 0; i < 4; i++) {
    display.setCursor(10, 15 + i * 12);
    display.print(i == choice ? "> " : "  ");
    display.print(names[i]);
  }
  display.display();

  if (digitalRead(SW) == LOW) {
    unsigned long pressedAt = millis();
    while (digitalRead(SW) == LOW) delay(10);
    delay(50);
    if (millis() - pressedAt > 1000) {
      startScreen();   // long press: back to the starting page
      return;
    }
    if (choice == 0) playSnake();
    else if (choice == 1) playPong();
    else if (choice == 2) playCar();
    else playBrick();
  }
  delay(20);
}