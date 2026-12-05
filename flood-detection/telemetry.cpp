/**
 * @file telemetry.cpp
 * @brief Telemetry functions for the flood detection system using Blynk.
 */

#include "secrets.h"

#include "telemetry.h"
#include "config.h"
#include <Arduino.h>
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

namespace telemetry {

/**
 * @brief Virtual pin for the water level data.
 * @details Defines the virtual pins used to send water level data to the Blynk platform.
 */
constexpr int VPIN_LEVEL = 0;                               // V0: water level (cm)

/**
 * @brief Virtual pin for the alert state string.
 * @details Defines the virtual pin used to send the alert state to the Blynk platform.
 */
constexpr int VPIN_STATE = 1;                               // V1: state string

/**
 * @brief Tracks the last alert state published to Blynk.
 * Used to generate notifications only when the state changes.
 */
static alerts::State lastPublishedState = alerts::State::NORMAL;

/**
 * @brief Initialize the telemetry system and connect to WiFi and Blynk
 * @note This function should be called in the setup() function of the Arduino sketch.
 */
void begin() {

    Blynk.config(BLYNK_AUTH_TOKEN);             // Configure Blynk without waiting for a connection.
    WiFi.mode(WIFI_STA);                        // Initialize Wi-Fi in station mode.
    WiFi.setAutoReconnect(true);                // Enable automatic reconnection after connection loss.
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);       // Initiate Wi-Fi connection without waiting for completion.
}


/**
 * @brief Run the telemetry system, processing Blynk events.
 * @note This function should be called in the loop() function of the Arduino sketch.
 */
void run() {
    if (WiFi.status() == WL_CONNECTED) {                    // Only run Blynk if WiFi is connected
        Blynk.run();                                        // Process Blynk events - keeps Blynk connection alive and handles incoming/outgoing data
    }
}


/**
 * @brief Publish the current water level and alert state to Blynk.
 * Generates a Blynk event when the alert state changes.
 * @param levelCm The current water level in centimeters.
 * @param state The current alert state.
 */
void publish(float levelCm, alerts::State state) {
    // Do not publish if disconnected from Blynk.
    if (!Blynk.connected()) return;

    // Publish the current water level and alert state.
    Blynk.virtualWrite(VPIN_LEVEL, levelCm);
    Blynk.virtualWrite(VPIN_STATE, alerts::name(state));

    // Generate an event only when the alert state changes.
    if (state != lastPublishedState) {

        switch (state) {
            case alerts::State::CAUTION:
                Blynk.logEvent("flood_caution");
                break;

            case alerts::State::WARNING:
                Blynk.logEvent("flood_warning");
                break;

            case alerts::State::DANGER:
                Blynk.logEvent("flood_danger");
                break;

            case alerts::State::SENSOR_FAULT:
                Blynk.logEvent("sensor_fault");
                break;

            case alerts::State::NORMAL:
                // No notification is required for Normal.
                break;
        }

        Serial.printf("Alert state changed: %s -> %s\n",
                      alerts::name(lastPublishedState),
                      alerts::name(state));

        // Store the state for comparison on the next publication.
        lastPublishedState = state;
    }

    Serial.printf("Telemetry Published\n");
}


/**
 * @brief Check if the telemetry system is connected to Blynk.
 * @return true if connected, false otherwise.
 */
bool isConnected() {
    return Blynk.connected();                               // Return true if connected to Blynk, false otherwise
}
} // namespace telemetry