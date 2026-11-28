#pragma once

#include <Arduino.h>

struct SensorData {
    // Environment (BME280)
    float temperature = NAN;
    float humidity = NAN;
    float bmePressure = NAN;

    // Light (GY-30 BH1750)
    float lux = NAN;

    // IMU (GY-521 MPU6050)
    float accelX = NAN;
    float accelY = NAN;
    float accelZ = NAN;
    float gyroX = NAN;
    float gyroY = NAN;
    float gyroZ = NAN;
    
    float accelMagnitude = NAN;
    float gyroMagnitude = NAN;
    float gyroZDps = NAN;
    float rollDeg = NAN;
    float pitchDeg = NAN;
    bool isMoving = false;
    bool isTurning = false;

    // Ultrasonic (HC-SR04)
    float obstacleDistanceCm = NAN;

    // Sound (KY-037)  
    int soundAnalog = 0;
    bool clapDetected = false;  

    // Pressure 
    int pressureAnalog = 0;
    bool pressurePressed = false; 
};

namespace AnalogSensors {
    void begin();
    void read(SensorData& data);
}

namespace I2CSensors {
    void begin();
    void read(SensorData& data);
    bool isBmeReady();
    bool isLightReady();
    bool isMpuReady();
}

namespace Sensors {
    void begin();
    void readAll(SensorData& data);
}

