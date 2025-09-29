#include <Arduino.h>
#include <FastLED.h>
#include <Preferences.h>
#include "scheduleMode.h"

// Preferences is in main.cpp
extern Preferences preferences;

// Status LED commands (defined in main.cpp)
enum statusLedCommand {
	LED_OFF = 0,
	LED_ON_GREEN = 1,
	LED_ON_RED = 2,
	LED_BLINK_GREEN_SLOW = 3,  // 1Hz
	LED_BLINK_GREEN_FAST = 4,  // 5Hz
	LED_BLINK_RED_SLOW = 5,	   // 1Hz
	LED_BLINK_RED_FAST = 6	   // 5Hz
};

class BrightnessManager {
  public:
	BrightnessManager() {}

	void begin() {
		load(preferences);
		scheduleModeManager.begin(preferences);
		setBrightness();
	}

	// Increase adjustment for current ambient bucket
	void increase() {
		if (inScheduleMode) {
			// Exit schedule mode and go to minimum brightness
			inScheduleMode = false;
			brightness = MIN_BRIGHTNESS;
		} else {
			brightness += BRIGHTNESS_STEP;
			if (brightness > MAX_BRIGHTNESS) {
				// Wrap to schedule mode after max brightness
				inScheduleMode = true;
				scheduleModeManager.toggleScheduleMode(preferences);
				flashPowerButtonForScheduleMode();
			} else {
				brightness = constrain(brightness, MIN_BRIGHTNESS, MAX_BRIGHTNESS);
			}
		}
		setBrightness();
	}

	void decrease() {
		if (inScheduleMode) {
			// Exit schedule mode and go to max brightness
			inScheduleMode = false;
			brightness = MAX_BRIGHTNESS;
		} else {
			brightness -= BRIGHTNESS_STEP;
			if (brightness < MIN_BRIGHTNESS) {
				// Wrap to schedule mode before minimum brightness
				inScheduleMode = true;
				scheduleModeManager.toggleScheduleMode(preferences);
				flashPowerButtonForScheduleMode();
			} else {
				brightness = constrain(brightness, MIN_BRIGHTNESS, MAX_BRIGHTNESS);
			}
		}
		setBrightness();
	}

	void toggle() {
		powerOn = !powerOn;
		setBrightness();
	}

	void setPower(bool power) {
		powerOn = power;
		setBrightness();
	}

	bool isScheduleModeActive() const {
		return inScheduleMode && scheduleModeManager.isScheduleModeEnabled();
	}

	void refreshBrightness() {
		setBrightness();
	}

	void save(Preferences &preferences) {
		preferences.begin("brightness");
		preferences.putInt("brightness", int(brightness));
		preferences.putBool("scheduleMode", inScheduleMode);
		preferences.end();
	}

	void load(Preferences &preferences) {
		preferences.begin("brightness");
		brightness = float(preferences.getInt("brightness", brightness));
		inScheduleMode = preferences.getBool("scheduleMode", false);
		preferences.end();
	}

	void update() {
		yield();  // Allow background tasks to run
	}

	void setBrightness() {
		uint8_t finalBrightness = 0;

		if (powerOn) {
			if (inScheduleMode && scheduleModeManager.isScheduleModeEnabled()) {
				// In schedule mode - check if LEDs should be off based on time
				if (scheduleModeManager.shouldLEDsBeOff()) {
					finalBrightness = 0;
					Serial.printf("Schedule Mode: LEDs OFF (time-based)\n");
				} else {
					// Schedule mode but outside off hours - use normal brightness
					float gamma = 2.2f;
					finalBrightness = static_cast<uint8_t>(pow((brightness / 255.0f), gamma) * 255.0f);
					Serial.printf("Schedule Mode: LEDs ON at %0.0f/255 (outside off hours)\n", brightness);
				}
			} else {
				// Normal brightness control
				float gamma = 2.2f;
				finalBrightness = static_cast<uint8_t>(pow((brightness / 255.0f), gamma) * 255.0f);
				Serial.printf("Brightness set to %0.0f/255%s\n", brightness,
							  inScheduleMode ? " (Schedule Mode OFF)" : "");
			}
		} else {
			Serial.println("LEDs OFF (power button)");
		}

		// Update the LEDs
		FastLED.setBrightness(finalBrightness);

		save(preferences);
	}


  private:
	float brightness = MIN_BRIGHTNESS + BRIGHTNESS_STEP;  // Current brightness level (0-255)
	bool powerOn = true;								  // Power state
	bool inScheduleMode = false;						  // Whether we're in schedule mode
	ScheduleModeManager scheduleModeManager;			  // Schedule mode manager instance

	/**
	 * @brief Flash the power button 3 times to indicate schedule mode activation
	 */
	void flashPowerButtonForScheduleMode();
};