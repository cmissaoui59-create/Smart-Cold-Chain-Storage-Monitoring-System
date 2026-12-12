#include "controller.h"
#include "config.h"

static SystemState state = STATE_NORMAL;
static AlarmCause  cause = CAUSE_NONE;
static bool compressorOn = false;
static bool tempAlarm = false;       // alarme temperature avec hysteresis
static bool lightWarn = false;
static bool doorWasOpen = false;
static uint32_t doorOpenSince = 0;
static uint32_t doorElapsedMs = 0;

void controller_init() {}

void controller_update(const SensorData& s, uint32_t now) {
  // 1) Duree d'ouverture de la porte (millis, non bloquant)
  if (s.doorOpen && !doorWasOpen) doorOpenSince = now;
  doorWasOpen = s.doorOpen;
  doorElapsedMs = s.doorOpen ? (now - doorOpenSince) : 0;
  bool doorTooLong = s.doorOpen && doorElapsedMs >= DOOR_TIMEOUT_MS;

  // 2) Alarme temperature avec hysteresis (8 C -> alarme, 7 C -> fin)
  if (s.tStorageValid) {
    if (s.tStorage > TEMP_ALARM_ON) tempAlarm = true;
    else if (s.tStorage <= TEMP_ALARM_OFF) tempAlarm = false;
  }

  // 3) Refroidissement avec hysteresis (6 C -> ON, 4 C -> OFF)
  if (!s.tStorageValid) {
    compressorOn = false;                 // securite : pas de mesure, pas de commande
  } else if (s.tStorage >= TEMP_COOL_ON) {
    compressorOn = true;
  } else if (s.tStorage <= TEMP_COOL_OFF) {
    compressorOn = false;
  }

  // 4) Avertissement lumiere (lampe oubliee / porte mal fermee)
  lightWarn = s.lightOn && !s.doorOpen;

  // 5) Cause d'alarme (par priorite). Les alarmes s'arretent automatiquement
  //    des que leur condition disparait (regle explicite du rapport).
  if (!s.tStorageValid)      cause = CAUSE_SENSOR_FAULT;
  else if (tempAlarm)        cause = CAUSE_TEMP_HIGH;
  else if (doorTooLong)      cause = CAUSE_DOOR_LONG;
  else                       cause = CAUSE_NONE;

  // 6) Machine a etats
  if (cause != CAUSE_NONE)   state = STATE_ALARM;
  else if (s.doorOpen)       state = STATE_DOOR_OPEN;
  else if (compressorOn)     state = STATE_COOLING;
  else                       state = STATE_NORMAL;
}

SystemState controller_state() { return state; }
AlarmCause  controller_cause() { return cause; }
bool controller_compressorOn() { return compressorOn; }
bool controller_lightWarning() { return lightWarn; }
uint32_t controller_doorOpenSeconds() { return doorElapsedMs / 1000UL; }

const char* controller_stateName(SystemState st) {
  switch (st) {
    case STATE_NORMAL:    return "NORMAL";
    case STATE_COOLING:   return "COOLING";
    case STATE_DOOR_OPEN: return "DOOR OPEN";
    case STATE_ALARM:     return "ALARME";
  }
  return "?";
}

const char* controller_causeName(AlarmCause c) {
  switch (c) {
    case CAUSE_SENSOR_FAULT: return "CAPTEUR HS";
    case CAUSE_TEMP_HIGH:    return "TEMP HAUTE";
    case CAUSE_DOOR_LONG:    return "PORTE >30s";
    default:                 return "";
  }
}
