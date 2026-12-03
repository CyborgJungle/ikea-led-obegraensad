#include "doorbell_art.h"
#include <math.h>

namespace
{
// rows sit further apart than columns on the lamp: lengths are in column
// widths, a row is this many
constexpr float ASPECT = 13.0f / 9.0f;
constexpr int SAMPLES = 4; // per LED and direction, for soft edges

// one ring: ding, dong, then quiet until the next ring
constexpr float CYCLE = DOORBELL_CYCLE_MS / 1000.0f;
constexpr float SWING = 1.4f;     // s, one swing out to the right, left and back
constexpr float SWING_ANGLE = 0.35f; // rad, about 20 degrees
constexpr float DING = SWING / 4; // the bell is furthest out: it strikes
constexpr float DONG = SWING * 3 / 4;

// a ripple grows from the bell at this speed, this wide, and is gone after LIFE
constexpr float RIPPLE_SPEED = 11.0f; // column widths per second
constexpr float RIPPLE_WIDTH = 1.3f;
constexpr float RIPPLE_LIFE = 1.9f;   // s

// the bell hangs from this point, the middle of the lamp a little up
constexpr float PIVOT_X = (COLS - 1) / 2.0f;
constexpr float PIVOT_Y = 2.6f * ASPECT;
// where the ripples start: the middle of the bell
constexpr float RIPPLE_FROM_Y = PIVOT_Y + 5.5f;

// how far the bell is swung at t seconds into a cycle
float swingAt(float t)
{
  return t < SWING ? SWING_ANGLE * sinf(2 * M_PI * t / SWING) : 0;
}

// is the point (u to the right, v down from the pivot, the bell upright) on the bell?
bool onBell(float u, float v, float clapperU)
{
  const float a = fabsf(u);
  // the crown it hangs from
  if (v >= 0 && v < 1.0f)
    return a < 0.8f;
  // a round dome
  if (v >= 1.0f && v < 3.0f)
  {
    const float k = (3.0f - v) / 2.0f;
    return a < 2.7f * sqrtf(1 - k * k);
  }
  // the sides, flaring out to the mouth
  if (v >= 3.0f && v < 8.2f)
  {
    const float k = (v - 3.0f) / 5.2f;
    return a < 2.7f + 1.7f * k * k;
  }
  // the lip
  if (v >= 8.2f && v < 9.3f)
    return a < 4.9f;
  // the clapper, swinging a little behind the bell
  const float cu = u - clapperU, cv = v - 10.2f;
  return cu * cu + cv * cv < 1.0f;
}

// a ripple born at birth seconds, seen at t: its brightness at distance d
float ripple(float t, float birth, float d)
{
  const float age = t - birth;
  if (age < 0 || age > RIPPLE_LIFE)
    return 0;
  const float radius = 4.0f + age * RIPPLE_SPEED;
  const float edge = 1 - fabsf(d - radius) / RIPPLE_WIDTH;
  if (edge <= 0)
    return 0;
  const float fade = 1 - age / RIPPLE_LIFE;
  return edge * edge * (3 - 2 * edge) * fade * fade;
}
} // namespace

void renderDoorbell(unsigned long elapsedMs, uint8_t *out)
{
  const float seconds = elapsedMs / 1000.0f;
  const float t = fmodf(seconds, CYCLE);
  const float angle = swingAt(t);
  // the clapper lags: it hangs on while the bell swings out
  const float clapperU = -angle * 2.2f;
  const float c = cosf(angle), s = sinf(angle);

  for (int row = 0; row < ROWS; row++)
  {
    for (int col = 0; col < COLS; col++)
    {
      // the bell, its edges softened by sampling the LED's area
      int hits = 0;
      for (int sy = 0; sy < SAMPLES; sy++)
      {
        for (int sx = 0; sx < SAMPLES; sx++)
        {
          const float x = col - 0.5f + (sx + 0.5f) / SAMPLES - PIVOT_X;
          const float y = (row - 0.5f + (sy + 0.5f) / SAMPLES) * ASPECT - PIVOT_Y;
          // turn the point back by the swing, to test against the upright bell
          const float u = x * c + y * s;
          const float v = -x * s + y * c;
          hits += onBell(u, v, clapperU);
        }
      }
      const float bell = hits / float(SAMPLES * SAMPLES);

      // the ripples of this ring's strikes, and the last ones of the ring before
      const float dx = col - PIVOT_X, dy = row * ASPECT - RIPPLE_FROM_Y;
      const float d = sqrtf(dx * dx + dy * dy);
      static constexpr float BIRTHS[] = {DING, DONG, DING - CYCLE, DONG - CYCLE};
      float waves = 0;
      for (float birth : BIRTHS)
        waves = fmaxf(waves, ripple(t, birth, d));
      // nothing rang before the first ring
      if (seconds < CYCLE && t < DING)
        waves = 0;

      const float level = bell + (1 - bell) * 0.75f * waves;
      // LEDs look brighter than they are in the dark tones
      const float lit = level * level;
      out[row * COLS + col] = lit < 0.03f ? 0 : (uint8_t)(lit * MAX_BRIGHTNESS + 0.5f);
    }
  }
}
