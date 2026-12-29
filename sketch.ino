const int LED = 18;
const int BUTTON = 4;

// SOS timings in ms: on, off, on, off...
int sos[] = {200,200,200,200,200,600,
             600,200,600,200,600,600,
             200,200,200,200,200,1400};

int mode = 0;  // 0=SOS, 1=slow, 2=fast, 3=off
int i = 0;     // position in SOS
bool ledOn = false;
unsigned long lastBlink = 0;

bool lastReading = HIGH;
bool buttonState = HIGH;
unsigned long lastChange = 0;

void startMode() {
  i = 0;
  lastBlink = millis();
  ledOn = (mode != 3);
  digitalWrite(LED, ledOn);
}

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP);
  startMode();
}

void loop() {
  // Button: wait 30 ms to ignore bouncing
  bool reading = digitalRead(BUTTON);
  if (reading != lastReading) {
    lastReading = reading;
    lastChange = millis();
  }
  if (millis() - lastChange > 30 && reading != buttonState) {
    buttonState = reading;
    if (buttonState == LOW) {   // pressed
      mode = (mode + 1) % 4;
      startMode();
    }
  }

  // Blinking
  if (mode == 3) return;
  int wait = 500;
  if (mode == 0) wait = sos[i];
  if (mode == 2) wait = 100;

  if (millis() - lastBlink >= wait) {
    lastBlink = millis();
    if (mode == 0) {
      i = (i + 1) % 18;
      ledOn = (i % 2 == 0);
    } else {
      ledOn = !ledOn;
    }
    digitalWrite(LED, ledOn);
  }
}
