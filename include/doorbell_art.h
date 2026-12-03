#pragma once

#include "constants.h"
#include <stdint.h>

// one ring: ding, dong and a quiet moment
constexpr unsigned long DOORBELL_CYCLE_MS = 2600;

// the doorbell at a moment since it started ringing: a bell swinging ding and
// dong, every strike sending a ripple out over the lamp. One brightness per
// LED, row by row
void renderDoorbell(unsigned long elapsedMs, uint8_t *out);
