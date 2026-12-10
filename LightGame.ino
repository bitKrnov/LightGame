#include <FastLED.h>

// --- HARDWARE CONFIGURATION ---
#define NUM_LEDS        54     // Total number of LEDs on the strip
#define DATA_PIN        6      // Data pin for WS2812B LED strip

// Feature Toggle: Set to true for backlit buttons, false for standard buttons
#define HAS_BUTTON_LEDS true

// Button Input Pins
#define BTN_RED_PIN     2      // RED Button
#define BTN_GREEN_PIN   3      // GREEN Button
#define BTN_BLUE_PIN    4      // BLUE Button

// Button Backlight LED Pins (Used only when HAS_BUTTON_LEDS is true)
#define LED_RED_PIN     10     // RED Button Backlight
#define LED_GREEN_PIN   11     // GREEN Button Backlight
#define LED_BLUE_PIN    12     // BLUE Button Backlight

#define MAX_BRIGHTNESS  64     // Brightness limit (64 / 255 = ~25%, safe for USB)
#define TOTAL_GAMES     9      // Total number of games

CRGB leds[NUM_LEDS];

// Game State Machine
enum GameState {
  STATE_MENU,
  STATE_COUNTDOWN,
  STATE_PLAYING,
  STATE_GAME_OVER
};

GameState currentState = STATE_MENU;
uint8_t selectedGame = 1;
uint32_t finalScore = 0;

// --- BUTTON & BACKLIGHT HELPER FUNCTIONS ---
void setButtonLEDs(bool redOn, bool greenOn, bool blueOn) {
#if HAS_BUTTON_LEDS
  digitalWrite(LED_RED_PIN, redOn ? HIGH : LOW);
  digitalWrite(LED_GREEN_PIN, greenOn ? HIGH : LOW);
  digitalWrite(LED_BLUE_PIN, blueOn ? HIGH : LOW);
#else
  (void)redOn;
  (void)greenOn;
  (void)blueOn;
#endif
}

bool isButtonPressed(uint8_t pin) {
  if (digitalRead(pin) == LOW) {
    delay(20); // Debounce delay
    if (digitalRead(pin) == LOW) {
      while (digitalRead(pin) == LOW); // Wait for release
      return true;
    }
  }
  return false;
}

uint8_t getPressedButtonsMask() {
  uint8_t mask = 0;
  if (digitalRead(BTN_RED_PIN) == LOW)   mask |= 0x01;
  if (digitalRead(BTN_GREEN_PIN) == LOW) mask |= 0x02;
  if (digitalRead(BTN_BLUE_PIN) == LOW)  mask |= 0x04;
  return mask;
}

CRGB getColorFromIndex(uint8_t idx) {
  switch (idx) {
    case 0: return CRGB::Red;
    case 1: return CRGB::Green;
    case 2: return CRGB::Blue;
    case 3: return CRGB::Yellow;    // R + G
    case 4: return CRGB::Magenta;   // R + B
    case 5: return CRGB::Cyan;      // G + B
    default: return CRGB::White;
  }
}

// --- SETUP ---
void setup() {
  FastLED.addLeds<WS2812B, DATA_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(MAX_BRIGHTNESS);
  
  // Power management limit: 5V and max 500mA for USB-C
  FastLED.setMaxPowerInVoltsAndMilliamps(5, 500);

  pinMode(BTN_RED_PIN, INPUT_PULLUP);
  pinMode(BTN_GREEN_PIN, INPUT_PULLUP);
  pinMode(BTN_BLUE_PIN, INPUT_PULLUP);

#if HAS_BUTTON_LEDS
  pinMode(LED_RED_PIN, OUTPUT);
  pinMode(LED_GREEN_PIN, OUTPUT);
  pinMode(LED_BLUE_PIN, OUTPUT);
  setButtonLEDs(false, false, false);
#endif

  randomSeed(analogRead(A0));
  FastLED.clear();
  FastLED.show();
}

// --- MAIN LOOP ---
void loop() {
  switch (currentState) {
    case STATE_MENU:
      runMenu();
      break;
    case STATE_COUNTDOWN:
      // Skip the green "GO!" flash for Game 4 (Simon Says) so it won't be confused with the first color
      runCountdown(selectedGame != 4);
      break;
    case STATE_PLAYING:
      launchSelectedGame(selectedGame);
      break;
    case STATE_GAME_OVER:
      runGameOverEffect();
      currentState = STATE_MENU;
      break;
  }
}

// ==========================================
// MENU, COUNTDOWN & EFFECTS
// ==========================================

void runMenu() {
  static unsigned long lastPulse = 0;
  static uint8_t pulseVal = 50;
  static int8_t pulseDir = 5;

  // All 3 buttons are active in the menu (Prev, Next, Confirm)
  setButtonLEDs(true, true, true);

  if (millis() - lastPulse > 15) {
    lastPulse = millis();
    pulseVal += pulseDir;
    if (pulseVal <= 40 || pulseVal >= 250) pulseDir = -pulseDir;
  }

  FastLED.clear();
  for (uint8_t i = 0; i < TOTAL_GAMES; i++) {
    if (i == (selectedGame - 1)) {
      leds[i] = CRGB(pulseVal, pulseVal, 0); // Selected game pulses yellow
    } else {
      leds[i] = CRGB(0, 0, 20);             // Other games glow dim blue
    }
  }
  FastLED.show();

  // Controls: Red = Previous | Green = Next | Blue = Confirm
  if (isButtonPressed(BTN_RED_PIN)) {
    selectedGame = (selectedGame > 1) ? selectedGame - 1 : TOTAL_GAMES;
  }
  if (isButtonPressed(BTN_GREEN_PIN)) {
    selectedGame = (selectedGame < TOTAL_GAMES) ? selectedGame + 1 : 1;
  }
  if (isButtonPressed(BTN_BLUE_PIN)) {
    currentState = STATE_COUNTDOWN;
  }
}

void runCountdown(bool showStartSignal) {
  FastLED.clear();
  FastLED.show();

  for (int step = 3; step >= 1; step--) {
    setButtonLEDs(true, false, false); // Red button lights up with red countdown
    FastLED.clear();
    for (int i = 0; i < step * 4; i++) {
      leds[i] = CRGB::Red;
    }
    FastLED.show();
    delay(500);

    setButtonLEDs(false, false, false);
    FastLED.clear();
    FastLED.show();
    delay(200);
  }

  if (showStartSignal) {
    setButtonLEDs(false, true, false); // Green button lights up on GO!
    fill_solid(leds, 20, CRGB::Green);
    FastLED.show();
    delay(300);

    setButtonLEDs(false, false, false);
    FastLED.clear();
    FastLED.show();
  } else {
    delay(250); // Brief pause before Simon Says starts playing
  }

  currentState = STATE_PLAYING;
}

void runGameOverEffect() {
  // Flash red strip & red button LED to indicate game over
  for (int i = 0; i < 3; i++) {
    setButtonLEDs(true, false, false);
    fill_solid(leds, NUM_LEDS, CRGB::Red);
    FastLED.show();
    delay(120);

    setButtonLEDs(false, false, false);
    FastLED.clear();
    FastLED.show();
    delay(120);
  }

  // Display score bar using green LEDs
  setButtonLEDs(false, true, false);
  FastLED.clear();
  uint16_t scoreLeds = min((uint16_t)finalScore, (uint16_t)NUM_LEDS);
  for (uint16_t i = 0; i < scoreLeds; i++) {
    leds[i] = CRGB::Green;
  }
  FastLED.show();
  delay(1500);
  setButtonLEDs(false, false, false);
}

void launchSelectedGame(uint8_t gameId) {
  finalScore = 0;
  switch (gameId) {
    case 1: playGame1_TargetShooter(); break;
    case 2: playGame2_ColorMixer(); break;
    case 3: playGame3_ReflexPingPong(); break;
    case 4: playGame4_SimonSays(); break;
    case 5: playGame5_LaserDodger(); break;
    case 6: playGame6_BombDefuse(); break;
    case 7: playGame7_SpeedDuel(); break;
    case 8: playGame8_GuitarHero(); break;
    case 9: playGame9_TugOfWar(); break;
  }
}

// ==========================================
// GAME 1: TARGET SHOOTER
// ==========================================
void playGame1_TargetShooter() {
  setButtonLEDs(true, true, true);
  int targetPos = NUM_LEDS - 1;
  uint8_t targetColorIndex = random(0, 3);
  CRGB targetColor = getColorFromIndex(targetColorIndex);

  unsigned long lastMoveTime = millis();
  int moveInterval = 120;

  while (true) {
    if (millis() - lastMoveTime > moveInterval) {
      lastMoveTime = millis();
      targetPos--;
      if (targetPos < 0) {
        setButtonLEDs(false, false, false);
        currentState = STATE_GAME_OVER;
        return;
      }
    }

    FastLED.clear();
    leds[targetPos] = targetColor;
    FastLED.show();

    int pressed = -1;
    if (digitalRead(BTN_RED_PIN) == LOW)   pressed = 0;
    if (digitalRead(BTN_GREEN_PIN) == LOW) pressed = 1;
    if (digitalRead(BTN_BLUE_PIN) == LOW)  pressed = 2;

    if (pressed != -1) {
      CRGB shotColor = getColorFromIndex(pressed);
      for (int i = 0; i <= targetPos; i++) {
        FastLED.clear();
        leds[targetPos] = targetColor;
        leds[i] = shotColor;
        FastLED.show();
        delay(6);
      }

      if (pressed == targetColorIndex) {
        finalScore++;
        if (moveInterval > 25) moveInterval -= 4;
        targetPos = NUM_LEDS - 1;
        targetColorIndex = random(0, 3);
        targetColor = getColorFromIndex(targetColorIndex);
        delay(100);
      } else {
        setButtonLEDs(false, false, false);
        currentState = STATE_GAME_OVER;
        return;
      }
    }
  }
}

// ==========================================
// GAME 2: COLOR MIXER
// ==========================================
void playGame2_ColorMixer() {
  setButtonLEDs(true, true, true);
  int targetPos = NUM_LEDS - 1;
  uint8_t targetType = random(0, 6); // 0-2 Primary colors, 3-5 Mixed colors
  CRGB targetColor = getColorFromIndex(targetType);

  unsigned long lastMoveTime = millis();
  int moveInterval = 140;

  while (true) {
    if (millis() - lastMoveTime > moveInterval) {
      lastMoveTime = millis();
      targetPos--;
      if (targetPos < 0) {
        setButtonLEDs(false, false, false);
        currentState = STATE_GAME_OVER;
        return;
      }
    }

    FastLED.clear();
    leds[targetPos] = targetColor;
    FastLED.show();

    uint8_t mask = getPressedButtonsMask();
    if (mask != 0) {
      delay(40); // Short window to register simultaneous dual-button press
      mask = getPressedButtonsMask();

      uint8_t shotType = 255;
      if (mask == 0x01) shotType = 0; // Red
      else if (mask == 0x02) shotType = 1; // Green
      else if (mask == 0x04) shotType = 2; // Blue
      else if (mask == 0x03) shotType = 3; // Yellow (R+G)
      else if (mask == 0x05) shotType = 4; // Magenta (R+B)
      else if (mask == 0x06) shotType = 5; // Cyan (G+B)

      if (shotType != 255) {
        CRGB shotColor = getColorFromIndex(shotType);
        for (int i = 0; i <= targetPos; i++) {
          FastLED.clear();
          leds[targetPos] = targetColor;
          leds[i] = shotColor;
          FastLED.show();
          delay(5);
        }

        if (shotType == targetType) {
          finalScore++;
          if (moveInterval > 35) moveInterval -= 4;
          targetPos = NUM_LEDS - 1;
          targetType = random(0, 6);
          targetColor = getColorFromIndex(targetType);
          while (getPressedButtonsMask() != 0); // Wait for button release
        } else {
          setButtonLEDs(false, false, false);
          currentState = STATE_GAME_OVER;
          return;
        }
      }
    }
  }
}

// ==========================================
// GAME 3: REFLEX PING-PONG
// ==========================================
void playGame3_ReflexPingPong() {
  setButtonLEDs(true, true, true);
  float ballPos = NUM_LEDS - 1;
  float ballSpeed = -0.4;
  uint8_t ballColorIdx = random(0, 3);

  while (true) {
    ballPos += ballSpeed;

    if (ballPos <= 0) {
      setButtonLEDs(false, false, false);
      currentState = STATE_GAME_OVER;
      return;
    }

    // Bounce off the far end of the LED strip and change color
    if (ballPos >= NUM_LEDS - 1 && ballSpeed > 0) {
      ballPos = NUM_LEDS - 1;
      ballSpeed = -ballSpeed;
      ballColorIdx = random(0, 3); // Change color at the end of the tape
    }

    FastLED.clear();
    // Bounce zone (first 3 LEDs)
    leds[0] = leds[1] = leds[2] = CRGB(15, 15, 15);
    leds[(int)ballPos] = getColorFromIndex(ballColorIdx);
    FastLED.show();

    int pressed = -1;
    if (digitalRead(BTN_RED_PIN) == LOW)   pressed = 0;
    if (digitalRead(BTN_GREEN_PIN) == LOW) pressed = 1;
    if (digitalRead(BTN_BLUE_PIN) == LOW)  pressed = 2;

    if (pressed != -1) {
      if (ballPos <= 4 && pressed == ballColorIdx && ballSpeed < 0) {
        ballSpeed = -ballSpeed * 1.08; // Accelerate ball after successful return
        finalScore++;
        while (digitalRead(BTN_RED_PIN) == LOW || digitalRead(BTN_GREEN_PIN) == LOW || digitalRead(BTN_BLUE_PIN) == LOW);
      } else if (ballPos > 4) {
        setButtonLEDs(false, false, false);
        currentState = STATE_GAME_OVER;
        return;
      }
    }
    delay(20);
  }
}

// ==========================================
// GAME 4: SIMON SAYS (MEMORY GAME)
// ==========================================
void playGame4_SimonSays() {
  uint8_t sequence[30];
  uint8_t seqLength = 0;
  int showTime = 700; // Slower initial color display (ms)
  int gapTime = 300;  // Slower initial pause between colors (ms)

  while (seqLength < 30) {
    sequence[seqLength] = random(0, 3);
    seqLength++;

    // Playback sequence (lights up both strip and matching button LED)
    for (uint8_t i = 0; i < seqLength; i++) {
      setButtonLEDs(sequence[i] == 0, sequence[i] == 1, sequence[i] == 2);
      FastLED.clear();
      fill_solid(leds, NUM_LEDS, getColorFromIndex(sequence[i]));
      FastLED.show();
      delay(showTime);

      setButtonLEDs(false, false, false);
      FastLED.clear();
      FastLED.show();
      delay(gapTime);
    }

    // Turn on all 3 button LEDs so player knows it's their turn
    setButtonLEDs(true, true, true);

    // Player repeats sequence
    for (uint8_t i = 0; i < seqLength; i++) {
      int pressed = -1;
      while (pressed == -1) {
        if (isButtonPressed(BTN_RED_PIN))   pressed = 0;
        if (isButtonPressed(BTN_GREEN_PIN)) pressed = 1;
        if (isButtonPressed(BTN_BLUE_PIN))  pressed = 2;
      }

      fill_solid(leds, NUM_LEDS, getColorFromIndex(pressed));
      FastLED.show();
      delay(180);
      FastLED.clear();
      FastLED.show();

      if (pressed != sequence[i]) {
        setButtonLEDs(false, false, false);
        currentState = STATE_GAME_OVER;
        return;
      }
    }
    setButtonLEDs(false, false, false);
    finalScore = seqLength;

    // Gradually speed up playback in subsequent rounds
    if (showTime > 250) showTime -= 25;
    if (gapTime > 120)  gapTime -= 10;

    delay(600);
  }
}

// ==========================================
// GAME 5: LASER DODGER
// ==========================================
void playGame5_LaserDodger() {
  int playerShield = 0; // 0=Red, 1=Green, 2=Blue
  int enemyPos = NUM_LEDS - 1;
  int enemyColorIdx = random(0, 3);
  unsigned long lastMove = millis();
  int speed = 70;

  while (true) {
    // Non-blocking button read: obstacle keeps moving even while button is held down
    if (digitalRead(BTN_RED_PIN) == LOW)   playerShield = 0;
    if (digitalRead(BTN_GREEN_PIN) == LOW) playerShield = 1;
    if (digitalRead(BTN_BLUE_PIN) == LOW)  playerShield = 2;

    // Active shield color lights up on the corresponding button
    setButtonLEDs(playerShield == 0, playerShield == 1, playerShield == 2);

    if (millis() - lastMove > speed) {
      lastMove = millis();
      enemyPos--;

      if (enemyPos == 0) {
        if (enemyColorIdx == playerShield) {
          finalScore++;
          enemyPos = NUM_LEDS - 1;
          enemyColorIdx = random(0, 3);
          if (speed > 20) speed -= 2;
        } else {
          setButtonLEDs(false, false, false);
          currentState = STATE_GAME_OVER;
          return;
        }
      }
    }

    FastLED.clear();
    leds[0] = getColorFromIndex(playerShield); // Player shield
    leds[enemyPos] = getColorFromIndex(enemyColorIdx); // Incoming obstacle
    FastLED.show();
    delay(10);
  }
}

// ==========================================
// GAME 6: BOMB DEFUSE
// ==========================================
void playGame6_BombDefuse() {
  setButtonLEDs(true, true, true);
  FastLED.clear();
  FastLED.show();

  int bombPos = 1; // Start visibly with the first LED lit
  int targetLed = random(12, NUM_LEDS - 10);
  int targetColorIdx = random(0, 3);
  int tickInterval = 100; // Initial fuse advance interval (ms)
  unsigned long lastTick = millis();

  // Proper debounce state tracking to prevent contact bounce double-triggers
  uint8_t stableMask = getPressedButtonsMask();
  uint8_t lastRawMask = stableMask;
  unsigned long lastDebounceTime = 0;

  while (true) {
    // Advance the bomb fuse
    if (millis() - lastTick > tickInterval) {
      lastTick = millis();
      bombPos++;
      if (bombPos >= NUM_LEDS) {
        setButtonLEDs(false, false, false);
        currentState = STATE_GAME_OVER;
        return;
      }
    }

    // Render fuse and target LED
    FastLED.clear();
    for (int i = 0; i < bombPos; i++) {
      leds[i] = CRGB::Red;
    }
    leds[targetLed] = getColorFromIndex(targetColorIdx);
    FastLED.show();

    // Non-blocking debounced edge detection
    uint8_t rawMask = getPressedButtonsMask();
    if (rawMask != lastRawMask) {
      lastDebounceTime = millis();
      lastRawMask = rawMask;
    }

    int pressed = -1;
    if ((millis() - lastDebounceTime) > 35) {
      if (rawMask != stableMask) {
        uint8_t newPress = rawMask & ~stableMask;
        stableMask = rawMask;

        if (newPress & 0x01)      pressed = 0;
        else if (newPress & 0x02) pressed = 1;
        else if (newPress & 0x04) pressed = 2;
      }
    }

    // Evaluate disarm attempt
    if (pressed != -1) {
      if (abs(bombPos - targetLed) <= 2 && pressed == targetColorIdx) {
        finalScore++;
        bombPos = max(1, bombPos - 15); // Disarming pushes fuse back
        targetLed = random(12, NUM_LEDS - 10);
        targetColorIdx = random(0, 3);
      } else {
        // Missed or wrong color: push fuse forward and speed up ticks
        bombPos = min(NUM_LEDS - 1, bombPos + 6);
        if (tickInterval > 35) tickInterval -= 15;
      }
    }

    delay(5);
  }
}

// ==========================================
// GAME 7: SPEED DUEL
// ==========================================
void playGame7_SpeedDuel() {
  const unsigned long maxReactionTime = 2000; // 2 seconds window to press the button

  while (true) {
    setButtonLEDs(false, false, false);
    FastLED.clear();
    FastLED.show();

    unsigned long waitDuration = random(2000, 5000);
    unsigned long waitStart = millis();

    // Wait for random delay; warn if pressed too early instead of ending the game
    while (millis() - waitStart < waitDuration) {
      if (getPressedButtonsMask() != 0) {
        fill_solid(leds, NUM_LEDS, CRGB(30, 0, 0));
        FastLED.show();
        delay(120);
        FastLED.clear();
        FastLED.show();
        while (getPressedButtonsMask() != 0);
        waitStart = millis();
        waitDuration = random(1500, 3500);
      }
      delay(10);
    }

    uint8_t targetColorIdx = random(0, 3);
    CRGB targetColor = getColorFromIndex(targetColorIdx);
    setButtonLEDs(true, true, true);

    unsigned long startTime = millis();
    bool roundCompleted = false;

    while (!roundCompleted) {
      unsigned long elapsed = millis() - startTime;

      // Time ran out before button was pressed -> Game Over
      if (elapsed >= maxReactionTime) {
        setButtonLEDs(false, false, false);
        currentState = STATE_GAME_OVER;
        return;
      }

      // Visual timer bar shrinking from full strip to 0 over maxReactionTime
      int activeLeds = map(maxReactionTime - elapsed, 0, maxReactionTime, 0, NUM_LEDS);
      FastLED.clear();
      fill_solid(leds, activeLeds, targetColor);
      FastLED.show();

      int pressed = -1;
      if (digitalRead(BTN_RED_PIN) == LOW)   pressed = 0;
      if (digitalRead(BTN_GREEN_PIN) == LOW) pressed = 1;
      if (digitalRead(BTN_BLUE_PIN) == LOW)  pressed = 2;

      if (pressed != -1) {
        if (pressed == targetColorIdx) {
          // Correct button: add round points and continue to the next round
          uint32_t roundPoints = (elapsed < 1000) ? (1000 - elapsed) / 20 : 1;
          if (roundPoints < 1) roundPoints = 1;
          finalScore += roundPoints;

          // Brief green confirmation flash
          setButtonLEDs(false, true, false);
          fill_solid(leds, NUM_LEDS, CRGB::Green);
          FastLED.show();
          delay(250);
          FastLED.clear();
          FastLED.show();

          // Wait until button is released before next round
          while (digitalRead(BTN_RED_PIN) == LOW ||
                 digitalRead(BTN_GREEN_PIN) == LOW ||
                 digitalRead(BTN_BLUE_PIN) == LOW) {
            delay(10);
          }
          roundCompleted = true;
        } else {
          // Wrong button pressed -> Game Over
          finalScore = 0;
          setButtonLEDs(false, false, false);
          currentState = STATE_GAME_OVER;
          return;
        }
      }

      delay(10);
    }
  }
}

// ==========================================
// GAME 8: 1D GUITAR HERO (RHYTHM GAME)
// ==========================================
struct Note {
  int pos;
  int colorIdx;
  bool active;
};

void playGame8_GuitarHero() {
  setButtonLEDs(true, true, true);
  Note notes[5];
  for (int i = 0; i < 5; i++) notes[i].active = false;

  // Slower start, then progressively faster movement and smaller hit zone
  unsigned long moveInterval = 140;     // Initial ms per step (slower start)
  unsigned long spawnInterval = 1800;   // Initial ms between new notes
  int hitZoneSize = 10;                 // Starts with 10 LEDs (indices 0..9)
  const int minHitZoneSize = 3;         // Minimum hit zone size (3 LEDs)

  unsigned long lastSpawn = millis();
  unsigned long lastMove = millis();

  // Debounced non-blocking edge detection state
  uint8_t stableMask = getPressedButtonsMask();
  uint8_t lastRawMask = stableMask;
  unsigned long lastDebounceTime = 0;

  while (true) {
    // Spawn notes
    if (millis() - lastSpawn > spawnInterval) {
      lastSpawn = millis();
      for (int i = 0; i < 5; i++) {
        if (!notes[i].active) {
          notes[i].pos = NUM_LEDS - 1;
          notes[i].colorIdx = random(0, 3);
          notes[i].active = true;
          break;
        }
      }
    }

    // Move notes continuously even if a button is held down
    if (millis() - lastMove > moveInterval) {
      lastMove = millis();
      for (int i = 0; i < 5; i++) {
        if (notes[i].active) {
          notes[i].pos--;
          if (notes[i].pos < 0) {
            setButtonLEDs(false, false, false);
            currentState = STATE_GAME_OVER;
            return;
          }
        }
      }
    }

    // Render hit zone (first hitZoneSize LEDs in dim white) and falling notes
    FastLED.clear();
    for (int i = 0; i < hitZoneSize && i < NUM_LEDS; i++) {
      leds[i] = CRGB(25, 25, 25);
    }
    for (int i = 0; i < 5; i++) {
      if (notes[i].active && notes[i].pos >= 0 && notes[i].pos < NUM_LEDS) {
        leds[notes[i].pos] = getColorFromIndex(notes[i].colorIdx);
      }
    }
    FastLED.show();

    // Non-blocking debounced edge detection
    uint8_t rawMask = getPressedButtonsMask();
    if (rawMask != lastRawMask) {
      lastDebounceTime = millis();
      lastRawMask = rawMask;
    }

    int pressed = -1;
    if ((millis() - lastDebounceTime) > 30) {
      if (rawMask != stableMask) {
        uint8_t newPress = rawMask & ~stableMask;
        stableMask = rawMask;

        if (newPress & 0x01)      pressed = 0;
        else if (newPress & 0x02) pressed = 1;
        else if (newPress & 0x04) pressed = 2;
      }
    }

    if (pressed != -1) {
      bool hit = false;
      for (int i = 0; i < 5; i++) {
        if (notes[i].active && notes[i].pos < hitZoneSize && notes[i].colorIdx == pressed) {
          notes[i].active = false;
          finalScore++;
          hit = true;

          // Speed up movement and spawning
          if (moveInterval > 45)  moveInterval -= 3;
          if (spawnInterval > 650) spawnInterval -= 35;

          // Shrink hit zone every 3 hits down to minHitZoneSize
          if (finalScore % 3 == 0 && hitZoneSize > minHitZoneSize) {
            hitZoneSize--;
          }
          break;
        }
      }
      if (!hit) {
        setButtonLEDs(false, false, false);
        currentState = STATE_GAME_OVER;
        return;
      }
    }

    delay(5);
  }
}

// ==========================================
// GAME 9: TUG OF WAR (2 PLAYERS)
// ==========================================
void playGame9_TugOfWar() {
  // Only Red (Player 1) and Blue (Player 2) buttons are used
  setButtonLEDs(true, false, true);
  int pos = NUM_LEDS / 2; // Light marker starts in center (LED 27)
  uint8_t prevMask = getPressedButtonsMask();

  while (true) {
    FastLED.clear();
    leds[pos] = CRGB::Yellow;
    // Goal lines
    leds[0] = CRGB::Red;
    leds[NUM_LEDS - 1] = CRGB::Blue;
    FastLED.show();

    // Non-blocking edge detection so one player holding a button cannot block the other
    uint8_t mask = getPressedButtonsMask();
    uint8_t newPress = mask & ~prevMask;
    prevMask = mask;

    // Player 1 (Red Button) pulls left
    if (newPress & 0x01) {
      pos--;
    }
    // Player 2 (Blue Button) pulls right
    if (newPress & 0x04) {
      pos++;
    }

    // Check win conditions
    if (pos <= 0) {
      finalScore = 1; // Player 1 wins
      setButtonLEDs(false, false, false);
      currentState = STATE_GAME_OVER;
      return;
    }
    if (pos >= NUM_LEDS - 1) {
      finalScore = NUM_LEDS; // Player 2 wins
      setButtonLEDs(false, false, false);
      currentState = STATE_GAME_OVER;
      return;
    }
    delay(15); // Short debounce delay without blocking the loop
  }
}