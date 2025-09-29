#include "scheduleMode.h"

void ScheduleModeManager::begin(Preferences& preferences) {
    load(preferences);
    Serial.printf("Schedule Mode initialized - Enabled: %s, Hours: %02d:00 - %02d:00\n",
                  scheduleEnabled ? "true" : "false", startHour, endHour);
}

void ScheduleModeManager::toggleScheduleMode(Preferences& preferences) {
    scheduleEnabled = !scheduleEnabled;
    save(preferences);

    Serial.printf("Schedule Mode %s - LEDs will be %s from %02d:00 to %02d:00\n",
                  scheduleEnabled ? "ENABLED" : "DISABLED",
                  scheduleEnabled ? "OFF" : "controlled normally",
                  startHour, endHour);
}

bool ScheduleModeManager::shouldLEDsBeOff() const {
    if (!scheduleEnabled) {
        return false;  // Schedule mode is disabled
    }

    time_t now = time(nullptr);
    if (now == 0) {
        return false;  // No time available, don't turn off LEDs
    }

    struct tm timeinfo;
    if (!localtime_r(&now, &timeinfo)) {
        return false;  // Failed to get local time
    }

    int currentHour = timeinfo.tm_hour;

    // Handle schedule that spans midnight
    if (startHour > endHour) {
        // Schedule spans midnight (e.g., 23:00 - 06:00)
        return (currentHour >= startHour || currentHour < endHour);
    } else {
        // Schedule within same day (e.g., 01:00 - 05:00)
        return (currentHour >= startHour && currentHour < endHour);
    }
}

void ScheduleModeManager::save(Preferences& preferences) {
    preferences.begin("schedule");
    preferences.putBool("enabled", scheduleEnabled);
    preferences.putInt("startHour", startHour);
    preferences.putInt("endHour", endHour);
    preferences.end();
}

void ScheduleModeManager::load(Preferences& preferences) {
    preferences.begin("schedule");
    scheduleEnabled = preferences.getBool("enabled", false);
    startHour = preferences.getInt("startHour", 23);  // Default: 11 PM
    endHour = preferences.getInt("endHour", 6);       // Default: 6 AM
    preferences.end();
}
