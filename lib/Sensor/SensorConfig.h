#pragma once

#include <Arduino.h>

namespace SensorsConfig {

// =====================================================
// Pins
// =====================================================

#define SDA_PIN 4
#define SCL_PIN 5

#define KY037_ANALOG_PIN A0 // 26
#define PRESSURE_PIN A1 // 27

#define ULTRASONIC_TRIG_PIN 10
#define ULTRASONIC_ECHO_PIN 11

// =====================================================
// Pressure switch
// =====================================================

#define PRESSURE_ON_THRESHOLD 2000
#define PRESSURE_OFF_THRESHOLD 1600
#define PRESSURE_DEBOUNCE_MS 50

// =====================================================
// Clap detection
// =====================================================

#define CLAP_SAMPLE_INTERVAL_MS 2
#define CLAP_WINDOW_MS 50
#define CLAP_COOLDOWN_MS 150
#define CLAP_THRESHOLD 205
#define CLAP_RELEASE_THRESHOLD 170

// =====================================================
// Ultrasonic sensor
// =====================================================

#define ULTRASONIC_READ_INTERVAL_MS 100
#define ULTRASONIC_TIMEOUT_US 25000

#define ULTRASONIC_SOUND_SPEED_CM_US 0.0343F
#define ULTRASONIC_MAX_DISTANCE_CM 450.0F

// =====================================================
// IMU processing
// =====================================================

#define GRAVITY_MS2 9.80665F

#define IMU_MOVING_ACCEL_DELTA_MS2 0.80F

#define IMU_TURNING_GYRO_THRESHOLD_RAD 0.15F

#define IMU_RAD_TO_DEG 57.2957795F

}