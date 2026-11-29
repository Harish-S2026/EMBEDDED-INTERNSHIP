
const int buttonPin = 2;
const int ledPin = 9;

// Shared between ISR and main program
volatile bool buttonPressed = false;

int brightness[] = {0, 64, 128, 191, 255};
int level = 0;

unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 30;

// Interrupt Service Routine
void buttonISR() {
  buttonPressed = true;
}

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);

  Serial.begin(9600);

  // External interrupt on pin 2
  attachInterrupt(
    digitalPinToInterrupt(buttonPin),
    buttonISR,
    FALLING
  );

  analogWrite(ledPin, brightness[level]);

  Serial.println("PWM LED Fader Started");
  Serial.println("Press the button to change brightness");
}

void loop() {

  if (buttonPressed) {

    // Clear interrupt flag
    noInterrupts();
    buttonPressed = false;
    interrupts();

    // Debouncing
    if (millis() - lastDebounceTime >= debounceDelay) {

      lastDebounceTime = millis();

      // Change brightness level
      level++;

      if (level >= 5) {
        level = 0;
      }

      // Generate PWM output
      analogWrite(ledPin, brightness[level]);

      Serial.print("Brightness: ");
      Serial.print(level * 25);
      Serial.println("%");
    }
  }
}
