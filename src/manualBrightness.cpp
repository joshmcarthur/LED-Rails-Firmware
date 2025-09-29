#include "manualBrightness.h"

// Forward declarations for status LED functions (defined in main.cpp)
extern void setStatusLedState(uint8_t pin, statusLedCommand command);

void BrightnessManager::flashPowerButtonForScheduleMode() {
    // Flash the power button 3 times to indicate schedule mode
    Serial.println("Flashing power button to indicate schedule mode activation");

    // Create a simple task to handle the flashing without blocking
    xTaskCreate([](void* pvParameters) {
        const int flashCount = 3;
        const int flashDuration = 200;  // ms
        const int flashInterval = 100;  // ms between flashes

        for (int i = 0; i < flashCount; i++) {
            // Turn power button LED on (green)
            setStatusLedState(POWER_BUTTON, LED_ON_GREEN);
            vTaskDelay(pdMS_TO_TICKS(flashDuration));

            // Turn power button LED off
            setStatusLedState(POWER_BUTTON, LED_OFF);

            if (i < flashCount - 1) {  // Don't delay after the last flash
                vTaskDelay(pdMS_TO_TICKS(flashInterval));
            }
        }

        // Clean up task
        vTaskDelete(NULL);
    }, "PowerButtonFlash", 1024, NULL, 1, NULL);
}
