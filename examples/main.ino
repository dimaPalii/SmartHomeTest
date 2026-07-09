const int BUTTON_PIN = 13;
const int LED_RED_PIN = 7;
const int LED_YELLOW_PIN = 4;
const int LED_GREEN_PIN = 2;

// TODO TBD - memory vs magic num antipatern
const int LED_PINS[3] = {LED_RED_PIN, LED_YELLOW_PIN, LED_GREEN_PIN};
const int LED_COUNT = 3;

const int DEBOUNCE_MS = 50;
const int STEP_DELAY_MS = 500;

int activeLed = 0;
int lastButtonState = HIGH;
int stableButtonState = HIGH;
int lastDebounceTime = 0;

bool cyclingMode = false;


void showLed(int led) {
  for (int i = 0; i < LED_COUNT; i++) {
    digitalWrite(LED_PINS[i], i == led ? HIGH : LOW);
  }
}

void allLedsOff() {
  showLed(-1);
}

bool debounceButton(int currentButtonState) {
  if (currentButtonState != lastButtonState) {
    lastDebounceTime = millis();
  }
  lastButtonState = currentButtonState;

  if ((millis() - lastDebounceTime) > DEBOUNCE_MS) {
    if (currentButtonState != stableButtonState) {
      stableButtonState = currentButtonState;

      if (stableButtonState == LOW) {
        return true;
      }
    }
  }
  return false;
}

void clickChangeBtnState() {
  if (debounceButton(digitalRead(BUTTON_PIN))) {
    activeLed = (activeLed + 1) % LED_COUNT;
    showLed(activeLed);
  }
}


void untilChangeBtnState () {
  if (debounceButton(digitalRead(BUTTON_PIN))) {
    if (activeLed < 0) {
      activeLed = 0;
      showLed(activeLed);
    } else {
      activeLed = -1;
      allLedsOff();
    }
    lastDebounceTime = millis();
  }
  if (activeLed >= 0 && (millis() - lastDebounceTime) > STEP_DELAY_MS) {
    activeLed = (activeLed + 1) % LED_COUNT;
    showLed(activeLed);
    lastDebounceTime = millis();
  }
}

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  for (int i = 0; i < LED_COUNT; i++) {
    pinMode(LED_PINS[i], OUTPUT);
  }

  //showLed(activeLed);
  allLedsOff();
}

void loop() {
  //clickChangeBtnState();
  untilChangeBtnState();
}
