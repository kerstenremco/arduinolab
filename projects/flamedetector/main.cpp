#include <Arduino.h>

#define FLAME_DIGITAL_PIN 12
#define FLAME_ANALOG_PIN A5
#define BUZZER_SIGNAL_PIN 13

const int segmentPins[] = {2, 3, 4, 5, 6, 7, 8};
const int digits[10][7] = {
  {1, 1, 1, 1, 1, 1, 0}, // 0
  {0, 1, 1, 0, 0, 0, 0}, // 1
  {1, 1, 0, 1, 1, 0, 1}, // 2
  {1, 1, 1, 1, 0, 0, 1}, // 3
  {0, 1, 1, 0, 0, 1, 1}, // 4
  {1, 0, 1, 1, 0, 1, 1}, // 5
  {1, 0, 1, 1, 1, 1, 1}, // 6
  {1, 1, 1, 0, 0, 0, 0}, // 7
  {1, 1, 1, 1, 1, 1, 1}, // 8
  {1, 1, 1, 1, 0, 1, 1}  // 9
};


bool flameDetected();
void displayDigit(int number);
int getValue();

void setup() {
  pinMode(FLAME_DIGITAL_PIN, INPUT);
  pinMode(FLAME_ANALOG_PIN, INPUT);

  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(BUZZER_SIGNAL_PIN, OUTPUT);

  for (int i = 0; i < 7; i++) {
    pinMode(segmentPins[i], OUTPUT);
  }

  Serial.begin(9600);
}

void loop() {
  displayDigit(getValue());
  if (flameDetected()) {
    digitalWrite(LED_BUILTIN, HIGH);
    digitalWrite(BUZZER_SIGNAL_PIN, HIGH);
    
  } else {
    digitalWrite(LED_BUILTIN, LOW);
    digitalWrite(BUZZER_SIGNAL_PIN, LOW);
  }
  delay(200);
}

bool flameDetected() {
  return digitalRead(FLAME_DIGITAL_PIN) == HIGH;
}

void displayDigit(int number) {
  for (int i = 0; i < 7; i++) {
    digitalWrite(segmentPins[i], digits[number][i]);
  }
}

int getValue() {
  int analog = analogRead(FLAME_ANALOG_PIN);
  if(analog > 900) {
    return 9;
  }
  return ceil(analog / 100.0);
}