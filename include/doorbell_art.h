#pragma once

#include "constants.h"
#include <stdint.h>

// one ring: ding, dong and a quiet moment, at normal speed
constexpr unsigned long DOORBELL_CYCLE_MS = 2200;

// the doorbell at a moment since it started ringing: rings pulsing out from
// the middle, two at a time, ding and dong. One brightness per LED, row by row
void renderDoorbell(unsigned long elapsedMs, uint8_t *out);
