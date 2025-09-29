#pragma once

#include <Arduino.h>
#include <Preferences.h>
#include <time.h>

/**
 * @brief Schedule mode manager for time-based LED control
 *
 * This class manages a schedule mode that can turn LEDs off during specified hours.
 * The schedule times are stored in preferences and checked against NTP time.
 */
class ScheduleModeManager {
public:
    ScheduleModeManager() {}

    /**
     * @brief Initialize the schedule mode manager
     *
     * @param preferences Reference to the Preferences object for storage
     */
    void begin(Preferences& preferences);

    /**
     * @brief Check if schedule mode is currently enabled
     *
     * @return true if schedule mode is active
     */
    bool isScheduleModeEnabled() const { return scheduleEnabled; }

    /**
     * @brief Toggle schedule mode on/off
     *
     * @param preferences Reference to the Preferences object for storage
     */
    void toggleScheduleMode(Preferences& preferences);

    /**
     * @brief Check if LEDs should be turned off based on current time
     *
     * @return true if LEDs should be off due to schedule
     */
    bool shouldLEDsBeOff() const;

    /**
     * @brief Get the start hour for the schedule (when LEDs turn off)
     *
     * @return Hour in 24-hour format (0-23)
     */
    int getStartHour() const { return startHour; }

    /**
     * @brief Get the end hour for the schedule (when LEDs turn on)
     *
     * @return Hour in 24-hour format (0-23)
     */
    int getEndHour() const { return endHour; }

    /**
     * @brief Save current settings to preferences
     *
     * @param preferences Reference to the Preferences object for storage
     */
    void save(Preferences& preferences);

    /**
     * @brief Load settings from preferences
     *
     * @param preferences Reference to the Preferences object for storage
     */
    void load(Preferences& preferences);

private:
    bool scheduleEnabled = false;  ///< Whether schedule mode is currently enabled
    int startHour = 23;           ///< Hour when LEDs should turn off (11 PM)
    int endHour = 6;              ///< Hour when LEDs should turn on (6 AM)
};
