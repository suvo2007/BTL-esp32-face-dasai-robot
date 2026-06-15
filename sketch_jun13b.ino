#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define TOUCH_PIN 4
#define BUZZER_PIN 25

bool touched = false;
unsigned long lastMoodChange = 0;
unsigned long moodInterval = 5000; // mood changes every ~5 sec (randomized)

// ---------- BONG TECH LAB LOGO (32x32 bitmap) ----------
const unsigned char logo_bmp[] PROGMEM = {
0x00, 0x00, 0x00, 0x00, 0x07, 0xE0, 0x07, 0xE0, 0x07, 0xE0, 0x07, 0xE0, 
0x1F, 0xF8, 0x3F, 0xFC, 0x7F, 0xFE, 0x7C, 0x3E, 0xFC, 0x3F, 0xF8, 0x1F, 
0xF8, 0x1F, 0xFC, 0x3F, 0xFC, 0x3F, 0xF8, 0x1F, 0xF8, 0x1F, 0xFC, 0x3F, 
0xFC, 0x3F, 0x7C, 0x3E, 0x7E, 0x7E, 0x3F, 0xFC, 0x1F, 0xF8, 0x0F, 0xF0, 
0x07, 0xE0, 0x07, 0xE0, 0x03, 0xC0, 0x03, 0xC0, 0x03, 0xC0, 0x03, 0xC0, 
0x01, 0x80, 0x00, 0x00
};

// ---------- SETUP ----------
void setup() {
  Serial.begin(115200);
  pinMode(TOUCH_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  randomSeed(analogRead(0));

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED init failed");
    while (1);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  bootAnimation();   // Runs ONCE only

  drawFace(0); // Start with normal happy face
  lastMoodChange = millis();
}

// ---------- BOOT / INTRO ANIMATION (runs only once) ----------
void bootAnimation() {
  // Step 1: Logo appears
  display.clearDisplay();
  display.drawBitmap(48, 2, logo_bmp, 32, 32, SSD1306_WHITE);
  display.display();
  tone(BUZZER_PIN, 1000, 100);
  delay(800);

  // Step 2: Typing animation for "Bong Tech Lab"
  String text = "Bong Tech Lab";
  display.setTextSize(1);

  for (int i = 1; i <= text.length(); i++) {
    display.clearDisplay();
    display.drawBitmap(48, 2, logo_bmp, 32, 32, SSD1306_WHITE);

    display.setCursor(8, 45);
    display.print(text.substring(0, i));

    display.display();
    tone(BUZZER_PIN, 1200, 30);
    delay(150);
  }

  delay(1000);

  // Step 3: Cute smiling face appears below the logo/text
  display.clearDisplay();
  display.drawBitmap(48, 2, logo_bmp, 32, 32, SSD1306_WHITE);
  display.setCursor(8, 45);
  display.print(text);

  // small cute smile mouth
  display.drawLine(50, 58, 60, 62, SSD1306_WHITE);
  display.drawLine(60, 62, 70, 58, SSD1306_WHITE);
  display.display();

  tone(BUZZER_PIN, 1500, 80);
  delay(150);
  tone(BUZZER_PIN, 1800, 80);
  delay(1200);

  // Step 4: Welcome flash effect
  for (int i = 0; i < 2; i++) {
    display.invertDisplay(true);
    delay(120);
    display.invertDisplay(false);
    delay(120);
  }

  display.clearDisplay();
  display.display();
}

// ---------- FACE DRAWING FUNCTION ----------
// state: 0 = normal/happy, 1 = big happy (touch reaction), 2 = surprised,
//        3 = sleepy, 4 = sad, 5 = angry/rage, 6 = excited
void drawFace(int state) {
  display.clearDisplay();

  switch (state) {

    case 0: // Normal happy face
      display.fillRoundRect(20, 20, 30, 30, 8, SSD1306_WHITE);
      display.fillRoundRect(78, 20, 30, 30, 8, SSD1306_WHITE);
      // gentle smile
      display.drawLine(40, 56, 55, 60, SSD1306_WHITE);
      display.drawLine(55, 60, 73, 60, SSD1306_WHITE);
      display.drawLine(73, 60, 88, 56, SSD1306_WHITE);
      break;

    case 1: // Big happy face (after touch)
      display.fillRoundRect(20, 30, 30, 10, 5, SSD1306_WHITE);
      display.fillRoundRect(78, 30, 30, 10, 5, SSD1306_WHITE);
      // wide smile
      display.drawLine(15, 50, 50, 50, SSD1306_WHITE);
      display.drawLine(50, 50, 64, 60, SSD1306_WHITE);
      display.drawLine(64, 60, 78, 50, SSD1306_WHITE);
      display.drawLine(78, 50, 113, 50, SSD1306_WHITE);
      break;

    case 2: // Surprised eyes (big circles)
      display.fillCircle(35, 30, 18, SSD1306_WHITE);
      display.fillCircle(93, 30, 18, SSD1306_WHITE);
      display.fillCircle(35, 30, 6, SSD1306_BLACK);
      display.fillCircle(93, 30, 6, SSD1306_BLACK);
      // small "o" mouth
      display.drawCircle(64, 55, 5, SSD1306_WHITE);
      break;

    case 3: // Sleepy eyes (thin lines)
      display.fillRoundRect(20, 35, 30, 5, 3, SSD1306_WHITE);
      display.fillRoundRect(78, 35, 30, 5, 3, SSD1306_WHITE);
      // neutral mouth
      display.drawLine(54, 58, 74, 58, SSD1306_WHITE);
      break;

    case 4: // Sad / mon kharap
      // droopy eyes (slanted rectangles)
      display.fillTriangle(15, 25, 50, 20, 50, 35, SSD1306_WHITE);
      display.fillTriangle(113, 25, 78, 20, 78, 35, SSD1306_WHITE);
      // frown mouth
      display.drawLine(45, 60, 60, 53, SSD1306_WHITE);
      display.drawLine(60, 53, 68, 53, SSD1306_WHITE);
      display.drawLine(68, 53, 83, 60, SSD1306_WHITE);
      // tear drop
      display.fillCircle(30, 45, 4, SSD1306_WHITE);
      display.drawLine(30, 45, 30, 55, SSD1306_WHITE);
      break;

    case 5: // Angry / Rage
      // angled angry eyes
      display.fillTriangle(15, 20, 50, 25, 50, 35, SSD1306_WHITE);
      display.fillTriangle(113, 20, 78, 25, 78, 35, SSD1306_WHITE);
      // angry eyebrow lines
      display.drawLine(10, 15, 50, 22, SSD1306_WHITE);
      display.drawLine(118, 15, 78, 22, SSD1306_WHITE);
      // gritted teeth mouth
      display.fillRoundRect(45, 52, 38, 10, 2, SSD1306_WHITE);
      for (int x = 50; x < 80; x += 8) {
        display.drawLine(x, 52, x, 62, SSD1306_BLACK);
      }
      break;

    case 6: // Excited / Khushi
      display.fillCircle(35, 28, 15, SSD1306_WHITE);
      display.fillCircle(93, 28, 15, SSD1306_WHITE);
      // sparkle marks
      display.drawLine(35, 5, 35, 12, SSD1306_WHITE);
      display.drawLine(93, 5, 93, 12, SSD1306_WHITE);
      // big open smile
      display.fillRoundRect(45, 50, 38, 14, 6, SSD1306_WHITE);
      break;
  }
  display.display();
}

// ---------- BUZZER SOUND EFFECTS ----------
void playTouchSound() {
  for (int i = 0; i < 2; i++) {
    tone(BUZZER_PIN, 1500, 80);
    delay(100);
  }
}

void playHappySound() {
  int notes[] = {523, 659, 784, 1046};
  for (int i = 0; i < 4; i++) {
    tone(BUZZER_PIN, notes[i], 100);
    delay(120);
  }
}

void playAngrySound() {
  for (int i = 0; i < 3; i++) {
    tone(BUZZER_PIN, 200, 150);
    delay(180);
  }
}

void playSadSound() {
  int notes[] = {600, 500, 400, 300};
  for (int i = 0; i < 4; i++) {
    tone(BUZZER_PIN, notes[i], 150);
    delay(180);
  }
}

void playExcitedSound() {
  int notes[] = {800, 1000, 1200, 1500, 1200, 1500};
  for (int i = 0; i < 6; i++) {
    tone(BUZZER_PIN, notes[i], 80);
    delay(90);
  }
}

// ---------- MAIN LOOP ----------
void loop() {
  int touchVal = digitalRead(TOUCH_PIN);

  // ---- TOUCH HANDLING (unchanged sequence + rage added) ----
  if (touchVal == HIGH && !touched) {
    touched = true;

    drawFace(2);          // surprised
    playTouchSound();
    delay(400);

    drawFace(1);          // happy
    playHappySound();
    delay(600);

    drawFace(5);          // rage / annoyed
    playAngrySound();
  }

  if (touchVal == LOW && touched) {
    touched = false;
    drawFace(0);
    lastMoodChange = millis(); // reset mood timer after touch ends
  }

  // ---- RANDOM MOOD CHANGES (idle, when not touched) ----
  if (!touched && millis() - lastMoodChange > moodInterval) {

    int mood = random(0, 5); // 0-4: pick a random idle mood

    switch (mood) {
      case 0: // happy
        drawFace(0);
        break;

      case 1: // sad / mon kharap
        drawFace(4);
        playSadSound();
        delay(800);
        drawFace(0);
        break;

      case 2: // excited / khushi
        drawFace(6);
        playExcitedSound();
        delay(800);
        drawFace(0);
        break;

      case 3: // sleepy
        drawFace(3);
        delay(1000);
        drawFace(0);
        break;

      case 4: // big happy
        drawFace(1);
        playHappySound();
        delay(800);
        drawFace(0);
        break;
    }

    // next mood change after random 4-8 seconds
    moodInterval = random(4000, 8000);
    lastMoodChange = millis();
  }
}