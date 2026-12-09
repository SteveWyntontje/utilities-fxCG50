#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "settingsProvider.hpp"
#include "constantsProvider.hpp"

// Stored as a file in storage memory (replaces the main memory/MCS entry)
#define SETTINGS_PATH "/utilset.dat"

static unsigned char settings[NUMBER_OF_SETTINGS+1];
static int settingsDirty = 0;

// Routines for accessing and setting settings
// NOTE: directly accessing the settings array is strictly forbidden!

unsigned char getSetting(const int setting) {
  return settings[setting];
}

void setSetting(const int setting, const unsigned char value, const int autosave) {
  settings[setting] = value;
  // writing flash is slow and risky, so saves are deferred to flushSettings()
  if (autosave) settingsDirty = 1;
}

void flushSettings() {
  if (!settingsDirty) return;
  settingsDirty = 0;
  saveSettings();
}

// Routines for saving and loading settings
int loadSettings() { // returns 0 on success, 1 if settings were reset (first run / incompatibility)
  int fd = open(SETTINGS_PATH, O_RDONLY);
  if (fd < 0) goto resetSettings; // no settings file
  {
    int size = read(fd, settings, sizeof(settings));
    close(fd);
    if (size != (int)sizeof(settings)) goto resetSettings;
  }

  // detect if the current settings file version is compatible with the one we're expecting.
  // file version is always the first byte, except for the settings files of versions 1.0 and
  // earlier.
  // for these, the filesize happened to be equal or smaller than 16 (checked above).
  // if we got here, the file is a "modern" one, so check the version byte.
  if (settings[0] != SETTINGSFILE_VERSION) goto resetSettings; // if incompatible, reset settings
  return 0;

  resetSettings:
  memset(settings+1, 0, (sizeof(settings)-1)*sizeof(unsigned char));
  // the defaults for some settings are not zero:
  settings[SETTING_DISPLAY_STATUSBAR] = 1;
  settings[SETTING_STARTUP_BRIGHTNESS] = 250;
  settings[SETTING_DISPLAY_FKEYS] = 1;
  settings[SETTING_PASSWORD_PRIVACY] = 1;
  settings[SETTING_SHOW_CALENDAR_EVENTS_COUNT] = 1;
  settings[SETTING_ENABLE_LOCK] = 1;
  settings[SETTING_CLOCK_SECONDS] = 1;
  settings[SETTING_DEFAULT_CALENDAR_VIEW] = 1;
  settings[SETTING_SHOW_CALENDAR_BUSY_MAP] = 1;
  settings[SETTING_CHRONO_NOTIFICATION_TYPE] = 1;
  settings[SETTING_FILE_MANAGER_SORT] = 1;
  settings[SETTING_FILE_MANAGER_SEARCH] = 1;
  settings[SETTING_TIMEZONE] = 51;
  return 1;
}

void saveSettings() {
  settings[SETTING_SELF_FILEVERSION] = SETTINGSFILE_VERSION;
  // overwrite the existing file in place; only recreate it if that fails
  int fd = open(SETTINGS_PATH, O_WRONLY);
  if (fd >= 0) {
    int n = write(fd, settings, sizeof(settings));
    close(fd);
    if (n == (int)sizeof(settings)) return;
    unlink(SETTINGS_PATH);
  }
  fd = open(SETTINGS_PATH, O_WRONLY | O_CREAT, 0644);
  if (fd < 0) return;
  write(fd, settings, sizeof(settings));
  close(fd);
}
