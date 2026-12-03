#pragma once

#include "PluginManager.h"

// Doorbell: rings pulsing out from the middle of the lamp, two at a time,
// ding and dong, until another mode is picked
class DoorbellPlugin : public Plugin
{
public:
  void setup() override;
  void loop() override;
  const char *getName() const override;

private:
  uint32_t startedAt = 0;
  unsigned long lastFrame = 0;
  bool drawn = false;
  uint8_t previousBrightness[ROWS * COLS];
};
