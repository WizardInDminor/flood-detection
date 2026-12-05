/**
 * @file sensor.cpp
 * @brief Ultrasonic acquisition with buffered, per-ping diagnostics.
 *
 * Records are captured during acquisition and printed after all pings.
 * Range checks, filtering, and water-level return values are unchanged.
 * Call from one task only; Serial must be initialized before begin().
 */

#include "sensor.h"
#include "config.h"
#include <Arduino.h>
#include <algorithm>
#include <cstdint>

namespace sensor {
namespace {

// Diagnostic switch; false suppresses this module's serial output.
constexpr bool LOG_SENSOR_DIAGNOSTICS = true;

// Existing acquisition settings, named here without changing their values.
constexpr uint32_t ECHO_TIMEOUT_US = 30000;
constexpr uint32_t INTER_PING_DELAY_MS = 30;
constexpr float SOUND_SPEED_CM_PER_US = 0.0343f;

static_assert(SENSOR_MEDIAN_SAMPLES > 0,
              "SENSOR_MEDIAN_SAMPLES must be positive");

enum class PingResult : uint8_t {
    ACCEPTED,
    TIMEOUT,
    BELOW_MIN,
    ABOVE_MAX
};

struct PingRecord {
    uint32_t triggerUs = 0;
    uint32_t gapUs = 0;
    uint32_t echoUs = 0;
    float distanceCm = -1.0f;
    PingResult result = PingResult::TIMEOUT;
    bool hasPreviousTrigger = false;
};

uint32_t cycleId = 0;
uint32_t lastTriggerUs = 0;
bool havePreviousTrigger = false;

const char* resultName(PingResult result) {
    switch (result) {
        case PingResult::ACCEPTED:  return "ACCEPTED";
        case PingResult::TIMEOUT:   return "TIMEOUT";
        case PingResult::BELOW_MIN: return "BELOW_MIN";
        case PingResult::ABOVE_MAX: return "ABOVE_MAX";
    }
    return "UNKNOWN";
}

/** @brief Measure one ping without printing during acquisition. */
float singlePingCm(PingRecord& record) {
    digitalWrite(PIN_TRIG, LOW);
    delayMicroseconds(2);

    // Software timestamp immediately before requesting the rising edge.
    const uint32_t triggerUs = static_cast<uint32_t>(micros());
    digitalWrite(PIN_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(PIN_TRIG, LOW);

    const uint32_t duration = static_cast<uint32_t>(
        pulseIn(PIN_ECHO, HIGH, ECHO_TIMEOUT_US));

    // Save diagnostics AFTER pulseIn(), not between trigger and capture.
    record.triggerUs = triggerUs;
    record.hasPreviousTrigger = havePreviousTrigger;
    record.gapUs = havePreviousTrigger ? triggerUs - lastTriggerUs : 0;
    record.echoUs = duration;
    lastTriggerUs = triggerUs;
    havePreviousTrigger = true;

    if (duration == 0) {
        record.distanceCm = -1.0f;  // Logged as NA, not zero distance.
        record.result = PingResult::TIMEOUT;
        return -1.0f;
    }

    // Preserve the raw converted distance, even when it is rejected.
    const float cm = duration * SOUND_SPEED_CM_PER_US / 2.0f;
    record.distanceCm = cm;

    if (cm < SENSOR_BLIND_ZONE_CM) {
        record.result = PingResult::BELOW_MIN;
        return -1.0f;
    }
    if (cm > SENSOR_MAX_RANGE_CM) {
        record.result = PingResult::ABOVE_MAX;
        return -1.0f;
    }

    record.result = PingResult::ACCEPTED;
    return cm;
}

/** @brief Print the completed batch in its original acquisition order. */
void logCycle(uint32_t id, uint32_t startMs, uint32_t acquisitionUs,
              const PingRecord* records, int accepted, float medianCm) {
    int timeouts = 0;
    int belowMin = 0;
    int aboveMax = 0;

    for (int i = 0; i < SENSOR_MEDIAN_SAMPLES; ++i) {
        const PingRecord& r = records[i];
        switch (r.result) {
            case PingResult::TIMEOUT:   ++timeouts; break;
            case PingResult::BELOW_MIN: ++belowMin; break;
            case PingResult::ABOVE_MAX: ++aboveMax; break;
            case PingResult::ACCEPTED:  break;
        }

        Serial.printf("PING cycle=%lu ping=%d trigger_us=%lu gap_us=",
                      static_cast<unsigned long>(id), i + 1,
                      static_cast<unsigned long>(r.triggerUs));
        if (r.hasPreviousTrigger) {
            Serial.printf("%lu", static_cast<unsigned long>(r.gapUs));
        } else {
            Serial.print("NA");
        }

        Serial.printf(" echo_us=%lu cm=",
                      static_cast<unsigned long>(r.echoUs));
        if (r.result == PingResult::TIMEOUT) {
            Serial.print("NA");
        } else {
            Serial.printf("%.2f", r.distanceCm);
        }
        Serial.printf(" result=%s\n", resultName(r.result));
    }

    Serial.printf(
        "CYCLE id=%lu start_ms=%lu acquisition_us=%lu "
        "attempted=%d accepted=%d timeout=%d below_min=%d "
        "above_max=%d median_cm=",
        static_cast<unsigned long>(id),
        static_cast<unsigned long>(startMs),
        static_cast<unsigned long>(acquisitionUs),
        SENSOR_MEDIAN_SAMPLES, accepted, timeouts, belowMin, aboveMax);

    if (accepted > 0) {
        Serial.printf("%.2f\n", medianCm);
    } else {
        Serial.println("NA");
    }
}

}  // namespace

void begin() {
    pinMode(PIN_TRIG, OUTPUT);
    pinMode(PIN_ECHO, INPUT);
    digitalWrite(PIN_TRIG, LOW);

    cycleId = 0;
    lastTriggerUs = 0;
    havePreviousTrigger = false;

    if (LOG_SENSOR_DIAGNOSTICS) {
        Serial.printf(
            "SENSOR_CONFIG mount_cm=%.2f min_cm=%.2f max_cm=%.2f "
            "samples=%d target_cycle_ms=%lu timeout_us=%lu "
            "inter_ping_delay_ms=%lu sound_cm_per_us=%.4f\n",
            MOUNT_HEIGHT_CM, SENSOR_BLIND_ZONE_CM, SENSOR_MAX_RANGE_CM,
            SENSOR_MEDIAN_SAMPLES,
            static_cast<unsigned long>(SENSOR_READ_INTERVAL_MS),
            static_cast<unsigned long>(ECHO_TIMEOUT_US),
            static_cast<unsigned long>(INTER_PING_DELAY_MS),
            SOUND_SPEED_CM_PER_US);
    }
}

float readDistanceCm() {
    const uint32_t id = ++cycleId;
    PingRecord records[SENSOR_MEDIAN_SAMPLES];
    float samples[SENSOR_MEDIAN_SAMPLES];
    int valid = 0;

    const uint32_t startMs = static_cast<uint32_t>(millis());
    const uint32_t startUs = static_cast<uint32_t>(micros());

    for (int i = 0; i < SENSOR_MEDIAN_SAMPLES; ++i) {
        const float d = singlePingCm(records[i]);
        if (d > 0) {
            samples[valid++] = d;
        }
        // Preserve the original delay, including after the final ping.
        delay(INTER_PING_DELAY_MS);
    }

    // Includes acquisition and all five delays; excludes sorting/logging.
    const uint32_t acquisitionUs =
        static_cast<uint32_t>(micros()) - startUs;

    float medianCm = -1.0f;
    if (valid > 0) {
        std::sort(samples, samples + valid);
        // Preserve the existing upper-middle choice for even counts.
        medianCm = samples[valid / 2];
    }

    // Do not return early on failure: failed batches also need logs.
    if (LOG_SENSOR_DIAGNOSTICS) {
        logCycle(id, startMs, acquisitionUs, records, valid, medianCm);
    }
    return medianCm;
}

float readWaterLevelCm() {
    const float d = readDistanceCm();
    if (d < 0) {
        if (LOG_SENSOR_DIAGNOSTICS) {
            Serial.printf(
                "LEVEL cycle=%lu raw_cm=NA reported_cm=-1.00 clamped=NA\n",
                static_cast<unsigned long>(cycleId));
        }
        return -1.0f;
    }

    const float rawLevelCm = MOUNT_HEIGHT_CM - d;
    const float levelCm = rawLevelCm < 0 ? 0.0f : rawLevelCm;

    if (LOG_SENSOR_DIAGNOSTICS) {
        Serial.printf(
            "LEVEL cycle=%lu raw_cm=%.2f reported_cm=%.2f clamped=%d\n",
            static_cast<unsigned long>(cycleId), rawLevelCm, levelCm,
            rawLevelCm < 0 ? 1 : 0);
    }
    return levelCm;
}

}  // namespace sensor