#pragma once

#include <Arduino.h>
#include <string>
#include "constants.h"

#ifdef ENABLE_STORAGE
#include <Preferences.h>
#endif

class Config
{
private:
#ifdef ENABLE_STORAGE
  Preferences preferences;
  bool storageAvailable;
#endif
  
  // Current values with safe defaults
  String weatherLocation;
  String ntpServer;
  String tzInfo;
  bool autoStartSchedule;
  String scrollText;
  uint16_t scrollSpeed;
  uint8_t scrollSize;
  String boardText;
  uint16_t boardSpeed;
  // per plugin id, percent of its normal pace (100); the mode clock runs at it
  uint16_t modeSpeeds[64];
  // Lavalamp's speed from before every mode had one, waiting to be moved over
  uint16_t legacyLavaSpeed;
  // bumped on every text change, the Text and Board plugins reload when it differs
  volatile uint32_t textVersion;
  uint16_t countdownSeconds;
  // bumped on every start, also with the same duration, to (re)start it
  volatile uint32_t countdownRun;
  // the plugin schedule runs only between these times ("HH:MM") when enabled
  bool scheduleHoursEnabled;
  String scheduleFrom;
  String scheduleTo;
  // bumped on a new duration or a reset: the countdown shows it and waits
  volatile uint32_t countdownReset;
  // how long Doorbell rings before the lamp goes back, 0: until changed
  uint16_t doorbellSeconds;
  bool initialized;

public:
  Config();
  
  // Initialize configuration - always succeeds with defaults if storage fails
  void begin();
  
  // Load from storage (safe - uses defaults on failure)
  void load();
  
  // Save to storage (safe - fails silently)
  void save();
  
  // Reset to hardcoded defaults
  void setDefaults();
  
  // Getters (always return valid values)
  String getWeatherLocation() const;
  String getNtpServer() const;
  String getTzInfo() const;
  bool getAutoStartSchedule() const;
  String getScrollText() const;
  uint16_t getScrollSpeed() const;
  uint8_t getScrollSize() const;
  String getBoardText() const;
  uint16_t getBoardSpeed() const;
  uint16_t getModeSpeed(int pluginId) const;
  uint32_t getTextVersion() const { return textVersion; }
  uint16_t getCountdownSeconds() const { return countdownSeconds; }
  uint32_t getCountdownRun() const { return countdownRun; }
  uint32_t getCountdownReset() const { return countdownReset; }
  uint16_t getDoorbellSeconds() const { return doorbellSeconds; }
  bool getScheduleHoursEnabled() const { return scheduleHoursEnabled; }
  String getScheduleFrom() const { return scheduleFrom; }
  String getScheduleTo() const { return scheduleTo; }
  bool isInitialized() const { return initialized; }
  
  // Setters with validation
  void setWeatherLocation(const String& location);
  void setNtpServer(const String& server);
  void setTzInfo(const String& tz);
  void setAutoStartSchedule(bool autoStart);
  void setScrollText(const String& text);
  void setScrollSpeed(int speed);
  void setScrollSize(int size);
  void setBoardText(const String& text);
  void setBoardSpeed(int speed);
  void setModeSpeed(int pluginId, int percent);
  // once, at start-up: gives Lavalamp the speed it had under its old key
  void adoptLegacyLavaSpeed(int pluginId);
  // sets the duration, a running countdown stops and waits for a start
  void setCountdownSeconds(int seconds);
  void startCountdown();
  void resetCountdown();
  void setDoorbellSeconds(int seconds);
  void setScheduleHours(bool enabled, const String& from, const String& to);

  static constexpr size_t SCROLL_TEXT_MAX_LENGTH = 200;
  static constexpr uint16_t SCROLL_SPEED_MIN = 20;  // ms per pixel
  static constexpr uint16_t SCROLL_SPEED_MAX = 250;
  enum ScrollSize : uint8_t { SIZE_SMALL, SIZE_MEDIUM, SIZE_LARGE };
  static constexpr size_t BOARD_TEXT_MAX_LENGTH = 500;
  static constexpr uint16_t MODE_SPEED_MIN = 25; // percent of the normal pace
  static constexpr uint16_t MODE_SPEED_MAX = 400;
  static constexpr uint16_t MODE_SPEED_DEFAULT = 100;
  static constexpr int MODE_SPEED_SLOTS = 64; // plugin ids below this
  static constexpr uint16_t COUNTDOWN_MAX_SECONDS = 5999; // 99:59
  static constexpr uint16_t DOORBELL_MAX_SECONDS = 600;
  
  // Export to JSON
  String toJson() const;
  
  // Import from JSON (validates input)
  bool fromJson(const String& json);
};

extern Config config;
