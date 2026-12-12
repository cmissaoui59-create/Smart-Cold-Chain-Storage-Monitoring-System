#pragma once
#include <Arduino.h>
#include "sensors.h"

enum SystemState { STATE_NORMAL, STATE_COOLING, STATE_DOOR_OPEN, STATE_ALARM };
enum AlarmCause  { CAUSE_NONE, CAUSE_SENSOR_FAULT, CAUSE_TEMP_HIGH, CAUSE_DOOR_LONG };

void controller_init();
void controller_update(const SensorData& s, uint32_t now);

SystemState controller_state();
AlarmCause  controller_cause();
bool        controller_compressorOn();
bool        controller_lightWarning();     // lumiere allumee porte fermee
uint32_t    controller_doorOpenSeconds();

const char* controller_stateName(SystemState st);
const char* controller_causeName(AlarmCause c);
