const int LED_PIN = 8;
const int BUTTON_PIN = 2;
const int BUZZER_PIN = 9;

unsigned long bestTime = 99999;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);   // button reads LOW when pressed
  pinMode(BUZZER_PIN, OUTPUT);
  Serial.begin(9600);
  randomSeed(analogRead(A0));          // makes the random wait different each time
  Serial.println("REACTION GAME: press the button when the LED turns ON!");
}

// Waits a random time. Returns false if the player pressed too early.
bool waitForLight() {
  unsigned long waitTime = random(2000, 5000);
  unsigned long t0 = millis();
  while (millis() - t0 < waitTime) {
    if (digitalRead(BUTTON_PIN) == LOW) {
      return false;
    }
  }
  return true;
}

void loop() {
  Serial.println("Get ready...");

  if (!waitForLight()) {
    Serial.println("Too early! Wait for the LED.");
    delay(1500);
    return;
  }

  digitalWrite(LED_PIN, HIGH);          // LED on: go!
  unsigned long start = millis();

  while (digitalRead(BUTTON_PIN) == HIGH) {
    // wait here until the button is pressed
  }

  unsigned long reaction = millis() - start;
  digitalWrite(LED_PIN, LOW);
  tone(BUZZER_PIN, 1000, 150);          // short beep

  Serial.print("Your time: ");
  Serial.print(reaction);
  Serial.println(" ms");

  if (reaction < bestTime) {
    bestTime = reaction;
    Serial.println("New best!");
  }
  Serial.print("Best: ");
  Serial.print(bestTime);
  Serial.println(" ms");
  Serial.println();

  delay(2000);                          // pause before the next round
}