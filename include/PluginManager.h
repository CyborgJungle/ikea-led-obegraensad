#pragma once

#include <Arduino.h>
#include <ArduinoJson.h>
#include <atomic>
#include <string>
#include <vector>

#include "screen.h"
#include "signs.h"
#include "websocket.h"

class Plugin
{
private:
  int id;

public:
  Plugin();

  virtual ~Plugin()
  {
  }

  virtual void teardown();
  virtual void websocketHook(JsonDocument &request);
  virtual void setup() = 0;
  virtual void loop();
  virtual const char *getName() const = 0;
  // false: start drawing at once, without the mode's number first
  virtual bool announces() const { return true; }

  void setId(int id);
  int getId() const;
};

class PluginManager
{
private:
  std::vector<Plugin *> plugins;
  Plugin *activePlugin = nullptr;
  int nextPluginId;
  int persistedPluginId = 1;
  // the mode shown before the current one, 0 for none
  int previousPluginId = 0;
  // a switch a plugin asked for from its loop, made before the next loop
  std::atomic<int> requestedPluginId{0};

  void renderPluginId(int pluginId);

public:
  PluginManager();

  int addPlugin(Plugin *plugin);
  // announce: show the new mode's number first
  void setActivePlugin(const char *pluginName, bool announce = true);
  void setActivePluginById(int pluginId, bool announce = true);
  void runActivePlugin();
  // for a plugin to leave for another mode: switches before its next loop,
  // without the number, and tells open apps
  void requestActivePlugin(int pluginId);
  void setupActivePlugin();
  void activateNextPlugin();
  void persistActivePlugin();
  void init();
  void activatePersistedPlugin();
  int getPersistedPluginId();
  int getPreviousPluginId() const { return previousPluginId; }
  Plugin *getActivePlugin() const;
  std::vector<Plugin *> &getAllPlugins();
  size_t getNumPlugins();
};

extern PluginManager pluginManager;
