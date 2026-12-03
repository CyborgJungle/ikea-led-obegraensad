#pragma once

#include "PluginManager.h"

// Doorbell: rings pulsing out from the middle of the lamp, two at a time,
// ding and dong. Made to be started by a home automation when the doorbell
// rings: after the time set in the app it goes back to the mode it
// interrupted by itself. Starting it again while it rings starts it over.
class DoorbellPlugin : public Plugin
{
public:
  void setup() override;
  void teardown() override;
  void loop() override;
  const char *getName() const override;
  bool announces() const override { return false; }

private:
  unsigned long startedAt = 0;
  unsigned long lastFrame = 0;
  bool drawn = false;
  uint8_t previousBrightness[ROWS * COLS];
};
