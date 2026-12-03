#include "plugins/DoorbellPlugin.h"
#include "doorbell_art.h"
#include "mode_clock.h"

namespace
{
constexpr unsigned long FRAME_INTERVAL = 33;
} // namespace

void DoorbellPlugin::setup()
{
  startedAt = modeMillis();
  lastFrame = 0;
  drawn = false;
  Screen.clear();
}

void DoorbellPlugin::loop()
{
  if (millis() - lastFrame < FRAME_INTERVAL)
  {
    return;
  }
  lastFrame = millis();

  // on the mode's clock, so the speed slider sets the pace
  uint8_t frame[ROWS * COLS];
  renderDoorbell(modeMillis() - startedAt, frame);
  for (uint16_t index = 0; index < ROWS * COLS; index++)
  {
    const uint8_t brightness = frame[index];
    if (!drawn || previousBrightness[index] != brightness)
    {
      Screen.setPixel(index % COLS, index / COLS, brightness > 0, brightness);
      previousBrightness[index] = brightness;
    }
  }
  drawn = true;
}

const char *DoorbellPlugin::getName() const
{
  return "Doorbell";
}
