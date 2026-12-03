#include "plugins/DoorbellPlugin.h"
#include "config.h"
#include "doorbell_art.h"

namespace
{
constexpr unsigned long FRAME_INTERVAL = 33;
} // namespace

void DoorbellPlugin::setup()
{
  startedAt = millis();
  lastFrame = 0;
  drawn = false;
  Screen.clear();
}

// switched away before its own switch back was made: that one is off
void DoorbellPlugin::teardown()
{
  pluginManager.requestActivePlugin(0);
}

void DoorbellPlugin::loop()
{
  const unsigned long elapsed = millis() - startedAt;

  // rung long enough: back to the mode it interrupted (in a routine, the
  // routine's mode) once the last ring has finished. With nothing before it,
  // it keeps ringing
  const unsigned long seconds = config.getDoorbellSeconds();
  const unsigned long rings = (seconds * 1000 + DOORBELL_CYCLE_MS - 1) / DOORBELL_CYCLE_MS;
  const int previous = pluginManager.getPreviousPluginId();
  if (seconds > 0 && elapsed >= rings * DOORBELL_CYCLE_MS && previous > 0 && previous != getId())
  {
    pluginManager.requestActivePlugin(previous);
    return;
  }

  if (millis() - lastFrame < FRAME_INTERVAL)
  {
    return;
  }
  lastFrame = millis();

  uint8_t frame[ROWS * COLS];
  renderDoorbell(elapsed, frame);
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
