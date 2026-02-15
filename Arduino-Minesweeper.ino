// --- PIN CONFIGURATION ---
const int numButtons = 7;
const int btnPins[] = {2, 3, 4, 5, 6, 7, 8};
const int buzzerPin = 9; // Passive Piezo on Pin 9

// --- GAME STATE VARIABLES ---
bool isMine[numButtons];
bool isCleared[numButtons];
int safeButtonsRemaining = 6; 
bool gameOver = false;

void setup() {
  Serial.begin(9600);
  pinMode(buzzerPin, OUTPUT);

  // Initialize buttons with Pullup - MUST have solid GND connection
  for (int i = 0; i < numButtons; i++) {
    pinMode(btnPins[i], INPUT_PULLUP);
  }

  Serial.println("\n========================================");
  Serial.println("   ARDUINO MINESWEEPER: PIEZO EDITION");
  Serial.println("========================================");
  
  waitForHardwareReset(); 
  startNewGame();
}

// Ensures no buttons are stuck down before starting
void waitForHardwareReset() {
  bool confirmedReset = false;
  Serial.println("\n[SYSTEM] WAITING FOR ALL BUTTONS TO BE RELEASED...");

  while (!confirmedReset) {
    int buttonsStillDown = 0;
    
    // Scramble seed
    randomSeed(micros() + analogRead(A1));

    for (int i = 0; i < numButtons; i++) {
      if (digitalRead(btnPins[i]) == LOW) { 
        buttonsStillDown++;
      }
    }

    if (buttonsStillDown == 0) {
      delay(300); // Buffer for mechanical spring bounce
      confirmedReset = true; 
    } else {
      static unsigned long lastMsg = 0;
      if (millis() - lastMsg > 2000) {
        Serial.print(">>> [STUCK BUTTON]: "); 
        Serial.print(buttonsStillDown); 
        Serial.println(" buttons active. Release to start.");
        lastMsg = millis();
      }
    }
  }

  Serial.println("[SUCCESS] Board Clear! New Game Loading...");
  tone(buzzerPin, 2500, 150); 
  delay(1000);
}

void startNewGame() {
  noTone(buzzerPin); 
  gameOver = false;
  safeButtonsRemaining = 6; 
  
  for (int i = 0; i < numButtons; i++) {
    isMine[i] = false;
    isCleared[i] = false;
  }

  // Pick one random mine
  int r = random(0, numButtons); 
  isMine[r] = true;

  Serial.println("----------------------------------------");
  Serial.print("[ADMIN] Mine Hidden at Pin: "); Serial.println(btnPins[r]);
  Serial.println("----------------------------------------");
}

void loop() {
  if (gameOver) {
    waitForHardwareReset(); 
    startNewGame(); 
    return;
  }

  for (int i = 0; i < numButtons; i++) {
    if (digitalRead(btnPins[i]) == LOW && !isCleared[i]) {
      
      // DEBOUNCE: Essential to stop "auto-pressing"
      delay(50); 
      if (digitalRead(btnPins[i]) == LOW) { 
        isCleared[i] = true;
        
        if (isMine[i]) {
          triggerExplosion();
        } else {
          safeButtonsRemaining--;
          Serial.print("SECURE: Button "); Serial.print(i + 1);
          Serial.print(" is SAFE. Remaining: "); Serial.println(safeButtonsRemaining);
          
          if (safeButtonsRemaining == 0) {
            triggerWin();
          } else {
            triggerSafeBeep();
          }
        }
      }
    }
  }
}

void triggerSafeBeep() {
  tone(buzzerPin, 1800, 80); 
}

void triggerExplosion() {
  gameOver = true;
  Serial.println("\n!!! BOOM !!! MINE HIT.");
  tone(buzzerPin, 120, 1000); 
  delay(1200);
}

void triggerWin() {
  gameOver = true;
  Serial.println("\n*** MISSION COMPLETE! ***");
  
  // VICTORY FANFARE
  // Rising Scale
  int notes[] = {800, 1000, 1200, 1400, 1600, 1800, 2000, 2200};
  for (int i = 0; i < 8; i++) {
    tone(buzzerPin, notes[i], 100);
    delay(150);
  }
  
  // Pulsing Victory Beats
  unsigned long startWin = millis();
  while (millis() - startWin < 3000) {
    tone(buzzerPin, 2500, 80);
    delay(100);
    tone(buzzerPin, 2000, 80);
    delay(100);
  }
  
  noTone(buzzerPin);
  Serial.println(">>> VICTORY! Reset buttons to play again.");
}
