#include "alarm.h"
#include "config.h"

static uint32_t lastToggle = 0;
static bool blink = false;

void alarm_init() {
  pinMode(PIN_COMPRESSOR, OUTPUT);
  pinMode(PIN_LED_OK, OUTPUT);
  pinMode(PIN_LED_ALARM, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_COMPRESSOR, LOW);
  digitalWrite(PIN_LED_OK, LOW);
  digitalWrite(PIN_LED_ALARM, LOW);
}

void alarm_update(SystemState st, bool compressorOn, uint32_t now) {
  // Clignotement commun (250 ms) sans delay()
  if (now - lastToggle >= 250) { lastToggle = now; blink = !blink; }

  digitalWrite(PIN_COMPRESSOR, compressorOn ? HIGH : LOW);

  switch (st) {
    case STATE_NORMAL:
    case STATE_COOLING:
      digitalWrite(PIN_LED_OK, HIGH);        // vert fixe
      digitalWrite(PIN_LED_ALARM, LOW);
      noTone(PIN_BUZZER);
      break;
    case STATE_DOOR_OPEN:
      digitalWrite(PIN_LED_OK, blink);       // vert clignotant
      digitalWrite(PIN_LED_ALARM, LOW);
      noTone(PIN_BUZZER);
      break;
    case STATE_ALARM:
      digitalWrite(PIN_LED_OK, LOW);
      digitalWrite(PIN_LED_ALARM, blink);    // rouge clignotant
      if (blink) tone(PIN_BUZZER, 2000); else noTone(PIN_BUZZER);
      break;
  }
}
