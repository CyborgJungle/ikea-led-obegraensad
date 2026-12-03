#include "doorbell_art.h"
#include <math.h>

namespace
{
// rows sit further apart than columns on the lamp: lengths are in column
// widths, a row is this many
constexpr float ASPECT = 13.0f / 9.0f;

// one ring: two pulses, ding and dong, then quiet until the next ring
constexpr float CYCLE = DOORBELL_CYCLE_MS / 1000.0f;
constexpr float PULSES[] = {0.0f, 0.45f};

// a ring grows from the middle at this speed, this wide, and has passed the
// corners after LIFE
constexpr float SPEED = 9.0f; // column widths per second
constexpr float WIDTH = 1.4f;
constexpr float LIFE = 1.6f; // s

// the middle, where the rings start: a small dot that flashes with each pulse
constexpr float CENTRE_X = (COLS - 1) / 2.0f;
constexpr float CENTRE_Y = (ROWS - 1) / 2.0f * ASPECT;
constexpr float DOT = 1.1f;
constexpr float DOT_REST = 0.25f; // its brightness between pulses
constexpr float FLASH = 0.35f;    // s for a pulse's flash to fade

float smooth(float edge) { return edge * edge * (3 - 2 * edge); }

// a ring born at birth seconds, seen at t: its brightness at distance d
float ring(float t, float birth, float d)
{
  const float age = t - birth;
  if (age < 0 || age > LIFE)
    return 0;
  const float edge = 1 - fabsf(d - age * SPEED) / WIDTH;
  if (edge <= 0)
    return 0;
  const float fade = 1 - age / LIFE;
  return smooth(edge) * fade;
}
} // namespace

void renderDoorbell(unsigned long elapsedMs, uint8_t *out)
{
  const float seconds = elapsedMs / 1000.0f;
  const float t = fmodf(seconds, CYCLE);

  // the dot flashes with a pulse and settles back
  float flash = 0;
  for (float pulse : PULSES)
  {
    if (t >= pulse && t < pulse + FLASH)
      flash = fmaxf(flash, 1 - (t - pulse) / FLASH);
  }
  const float dotLevel = DOT_REST + (1 - DOT_REST) * flash;

  for (int row = 0; row < ROWS; row++)
  {
    for (int col = 0; col < COLS; col++)
    {
      const float dx = col - CENTRE_X, dy = row * ASPECT - CENTRE_Y;
      const float d = sqrtf(dx * dx + dy * dy);

      // this ring's pulses, and the last of the ring before (none before the first)
      float level = 0;
      for (float pulse : PULSES)
      {
        level = fmaxf(level, ring(t, pulse, d));
        if (seconds >= CYCLE)
          level = fmaxf(level, ring(t, pulse - CYCLE, d));
      }
      if (d < DOT + 1)
        level = fmaxf(level, dotLevel * smooth(fminf(1, DOT + 1 - d)));

      // LEDs look brighter than they are in the dark tones
      const float lit = level * level;
      out[row * COLS + col] = lit < 0.03f ? 0 : (uint8_t)(lit * MAX_BRIGHTNESS + 0.5f);
    }
  }
}
