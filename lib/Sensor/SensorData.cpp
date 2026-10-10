#include "SensorData.h"
#include "SensorConfig.h"

#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <BH1750.h>
#include <Adafruit_MPU6050.h>

// =====================================================
// Analog sensor internal state
// =====================================================
namespace {

    // -------------------------
    // Clap detector state
    // -------------------------
    unsigned long clapWindowStart = 0;
    unsigned long lastClapTime = 0;

    int clapPeak = 0;
    bool clapArmed = true;

    // -------------------------
    // Pressure switch state
    // -------------------------
    bool pressureRaw = false;
    bool pressureStable = false;
    unsigned long pressureEdgeTime = 0;

    // -------------------------
    // Ultrasonic state
    // -------------------------
    unsigned long ultrasonicLastRead = 0;
}

// =====================================================
// I2C sensor internal state
// =====================================================
namespace {

    Adafruit_BME280 bme;
    BH1750 lightMeter;
    Adafruit_MPU6050 mpu;

    bool bmeOK = false;
    bool lightOK = false;
    bool mpuOK = false;

}

// =====================================================
// AnalogSensors
// =====================================================
namespace AnalogSensors {

void begin() {
    analogReadResolution(12);

    pinMode(ULTRASONIC_TRIG_PIN, OUTPUT);
    pinMode(ULTRASONIC_ECHO_PIN, INPUT);

    digitalWrite(ULTRASONIC_TRIG_PIN, LOW);

    unsigned long now = millis();

    // Initialize clap detector
    clapWindowStart = now;
    lastClapTime = 0;
    clapPeak = 0;
    clapArmed = true;

    // Initialize pressure switch
    pressureRaw = false;
    pressureStable = false;
    pressureEdgeTime = now;

    // Initialize ultrasonic timer
    ultrasonicLastRead = 0;
}

void read(SensorData& data) {
    unsigned long now = millis();

    data.clapDetected = false;

    // =================================================
    // 1. Read analog sensors
    // =================================================
    data.soundAnalog = analogRead(KY037_ANALOG_PIN);
    data.pressureAnalog = analogRead(PRESSURE_PIN);

    // =================================================
    // 2. Clap detection
    // =================================================

    // Start a new peak-detection window
    if (now - clapWindowStart >= CLAP_WINDOW_MS) {
        clapWindowStart = now;
        clapPeak = 0;
    }

    // Record the maximum sound value in this window
    if (data.soundAnalog > clapPeak) {
        clapPeak = data.soundAnalog;
    }

    // Detect one clap event
    if (clapArmed &&
        clapPeak >= CLAP_THRESHOLD &&
        now - lastClapTime >= CLAP_COOLDOWN_MS) {

        lastClapTime = now;
        clapArmed = false;

        // This is the event flag for a newly detected clap
        data.clapDetected = true;
    }

    // Re-arm after the sound level has fallen
    if (!clapArmed &&
        data.soundAnalog < CLAP_RELEASE_THRESHOLD) {

        clapArmed = true;
    }

    // =================================================
    // 3. Pressure switch detection
    // =================================================
    bool newPressureRaw;

    if (!pressureRaw) {
        newPressureRaw =
            data.pressureAnalog > PRESSURE_ON_THRESHOLD;
    } else {
        newPressureRaw =
            data.pressureAnalog > PRESSURE_OFF_THRESHOLD;
    }

    // Raw pressure state changed
    if (newPressureRaw != pressureRaw) {
        pressureRaw = newPressureRaw;
        pressureEdgeTime = now;
    }

    // Confirm the new state after debounce time
    if (newPressureRaw != pressureStable &&
        now - pressureEdgeTime >= PRESSURE_DEBOUNCE_MS) {

        pressureStable = newPressureRaw;
    }

    // This represents the current stable pressure state
    data.pressurePressed = pressureStable;

    // =================================================
    // 4. Ultrasonic sensor
    // =================================================
    if (now - ultrasonicLastRead >= ULTRASONIC_READ_INTERVAL_MS) {
        ultrasonicLastRead = now;

        digitalWrite(ULTRASONIC_TRIG_PIN, LOW);
        delayMicroseconds(3);

        digitalWrite(ULTRASONIC_TRIG_PIN, HIGH);
        delayMicroseconds(10);

        digitalWrite(ULTRASONIC_TRIG_PIN, LOW);

        unsigned long duration = pulseIn(
            ULTRASONIC_ECHO_PIN,
            HIGH,
            ULTRASONIC_TIMEOUT_US
        );

        if (duration == 0) {
            data.obstacleDistanceCm = NAN;
        } else {
            float distanceCm = duration * ULTRASONIC_SOUND_SPEED_CM_US / 2.0F;

            if (distanceCm > 0.0F && distanceCm <= ULTRASONIC_MAX_DISTANCE_CM) {
                data.obstacleDistanceCm = distanceCm;
            } else {
                data.obstacleDistanceCm = NAN;
            }
        }
    }
}

}

// =====================================================
// I2CSensors
// =====================================================
namespace I2CSensors {

void begin() {
    Wire.setSDA(SDA_PIN);
    Wire.setSCL(SCL_PIN);
    Wire.begin();

    // -------------------------
    // BME280
    // -------------------------
    bmeOK = bme.begin(0x76);

    if (!bmeOK) {
        bmeOK = bme.begin(0x77);
    }

    if (!bmeOK) {
        Serial.println("BME280 failed");
    }

    // -------------------------
    // BH1750
    // -------------------------
    lightOK = lightMeter.begin(
        BH1750::CONTINUOUS_HIGH_RES_MODE
    );

    if (!lightOK) {
        Serial.println("BH1750 failed");
    }

    // -------------------------
    // MPU6050
    // -------------------------
    if (mpu.begin(0x68, &Wire)) {
        mpuOK = true;

        mpu.setAccelerometerRange(
            MPU6050_RANGE_8_G
        );

        mpu.setGyroRange(
            MPU6050_RANGE_500_DEG
        );

        mpu.setFilterBandwidth(
            MPU6050_BAND_21_HZ
        );
    } else {
        Serial.println("MPU6050 failed");
    }
}

void read(SensorData& data) {
    // =================================================
    // BME280
    // =================================================
    if (bmeOK) {
        data.temperature = bme.readTemperature();
        data.humidity = bme.readHumidity();
        data.bmePressure = bme.readPressure() / 100.0F;
    }

    // =================================================
    // BH1750
    // =================================================
    if (lightOK) {
        data.lux = lightMeter.readLightLevel();
    }

    // =================================================
    // MPU6050
    // =================================================
    if (mpuOK) {
        sensors_event_t accel;
        sensors_event_t gyro;
        sensors_event_t temp;

        mpu.getEvent(&accel, &gyro, &temp);

        data.accelX = accel.acceleration.x;
        data.accelY = accel.acceleration.y;
        data.accelZ = accel.acceleration.z;

        data.gyroX = gyro.gyro.x;
        data.gyroY = gyro.gyro.y;
        data.gyroZ = gyro.gyro.z;

        data.accelMagnitude = sqrtf(
            sq(data.accelX) +
            sq(data.accelY) +
            sq(data.accelZ)
        );

        data.gyroMagnitude = sqrtf(
            sq(data.gyroX) +
            sq(data.gyroY) +
            sq(data.gyroZ)
        );

        data.gyroZDps =
            data.gyroZ * IMU_RAD_TO_DEG;

        data.rollDeg =
            atan2f(
                data.accelY,
                data.accelZ
            ) * IMU_RAD_TO_DEG;

        data.pitchDeg =
            atan2f(
                -data.accelX,
                sqrtf(
                    sq(data.accelY) +
                    sq(data.accelZ)
                )
            ) * IMU_RAD_TO_DEG;

        data.isMoving =
            fabsf(
                data.accelMagnitude - GRAVITY_MS2
            ) >= IMU_MOVING_ACCEL_DELTA_MS2;

        data.isTurning =
            fabsf(data.gyroZ) >=
            IMU_TURNING_GYRO_THRESHOLD_RAD;
    }
}

bool isBmeReady() {
    return bmeOK;
}

bool isLightReady() {
    return lightOK;
}

bool isMpuReady() {
    return mpuOK;
}

}

// =====================================================
// Sensors convenience functions
// =====================================================
namespace Sensors {

void begin() {
    AnalogSensors::begin();
    I2CSensors::begin();
}

void readAll(SensorData& data) {
    AnalogSensors::read(data);
    I2CSensors::read(data);
}

}