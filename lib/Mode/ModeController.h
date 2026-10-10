#pragma once

#include <Arduino.h>
#include <cstdint>

class ModeController {
public:
    enum class Mode : uint8_t {
        Standby = 0,
        Interactive = 1,
        Explore = 2
    };

    void begin();
    void update(bool pressurePressed);

    Mode getMode() const;
    uint8_t getModeValue() const;

private:
    void switchToNextMode();

    Mode currentMode = Mode::Standby;

    bool previousPressed = false;
    bool longPressHandled = false;

    unsigned long pressedStartTime = 0;

    static constexpr unsigned long LONG_PRESS_MS = 1000;
};
// #include <Arduino.h>
// #include <SensorData.h>
// #include <OledDisplay.h>
// #include <PicoTime.h>

// // =====================================================
// // Display mode
// // =====================================================

// enum class DisplayMode : uint8_t {
//     Standby = 0,
//     Interactive = 1,
//     Explore = 2
// };

// DisplayMode displayMode = DisplayMode::Standby;

// // =====================================================
// // Pressure long-press state
// // =====================================================

// bool previousPressurePressed = false;
// bool longPressHandled = false;

// unsigned long pressurePressedTime = 0;

// constexpr unsigned long LONG_PRESS_TIME_MS = 1000;

// // =====================================================
// // OLED update timing
// // =====================================================

// unsigned long lastDisplayUpdate = 0;

// uint8_t previousDisplayMode = 255;
// bool displayNeedsUpdate = true;

// constexpr unsigned long STANDBY_UPDATE_INTERVAL_MS = 500;
// constexpr unsigned long ANIMATION_UPDATE_INTERVAL_MS = 150;

// // =====================================================
// // Mode switching
// // =====================================================

// void updateDisplayMode(bool pressurePressed) {
//     const unsigned long now = millis();

//     // Pressure sensor has just been pressed
//     if (pressurePressed && !previousPressurePressed) {
//         pressurePressedTime = now;
//         longPressHandled = false;
//     }

//     // Pressure sensor has just been released
//     if (!pressurePressed && previousPressurePressed) {
//         pressurePressedTime = 0;
//         longPressHandled = false;
//     }

//     // Long press for one second
//     if (pressurePressed &&
//         !longPressHandled &&
//         (now - pressurePressedTime >= LONG_PRESS_TIME_MS)) {

//         switch (displayMode) {
//             case DisplayMode::Standby:
//                 displayMode = DisplayMode::Interactive;
//                 break;

//             case DisplayMode::Interactive:
//                 displayMode = DisplayMode::Explore;
//                 break;

//             case DisplayMode::Explore:
//                 displayMode = DisplayMode::Standby;
//                 break;
//         }

//         longPressHandled = true;
//         displayNeedsUpdate = true;

//         Serial.print("Display mode: ");
//         Serial.println(
//             static_cast<uint8_t>(displayMode)
//         );
//     }

//     previousPressurePressed = pressurePressed;
// }

// // =====================================================
// // Setup
// // =====================================================

// void setup() {
//     Serial.begin(115200);

//     Time.begin(
//         2026,
//         10,
//         6,
//         2,
//         14,
//         30,
//         0
//     );

//     Sensors::begin();
//     OledDisplay::begin();
// }

// // =====================================================
// // Main loop
// // =====================================================

// void loop() {
//     SensorData sensorData;

//     // Keep reading all sensors
//     Sensors::readAll(sensorData);

//     // Use pressurePressed from SensorData
//     updateDisplayMode(sensorData.pressurePressed);

//     const uint8_t mode =
//         static_cast<uint8_t>(displayMode);

//     // Send the current mode to the OLED library
//     OledDisplay::setMode(mode);

//     // Detect mode changes
//     if (mode != previousDisplayMode) {
//         previousDisplayMode = mode;
//         displayNeedsUpdate = true;
//     }

//     const unsigned long now = millis();

//     const unsigned long updateInterval =
//         displayMode == DisplayMode::Standby
//             ? STANDBY_UPDATE_INTERVAL_MS
//             : ANIMATION_UPDATE_INTERVAL_MS;

//     // Do not update the OLED too frequently
//     if (!displayNeedsUpdate &&
//         now - lastDisplayUpdate < updateInterval) {
//         return;
//     }

//     lastDisplayUpdate = now;
//     displayNeedsUpdate = false;

//     // Mode 0: Standby
//     if (displayMode == DisplayMode::Standby) {
//         OledDisplay::setEnvironmentData(
//             Time.getHHMM(),
//             sensorData.temperature,
//             sensorData.humidity,
//             sensorData.bmePressure,
//             sensorData.lux
//         );
//     }

//     // Mode 1 and Mode 2: Animation
//     else {
//         OledDisplay::setEnvironmentData(
//             "--:--",
//             sensorData.temperature,
//             sensorData.humidity,
//             sensorData.bmePressure,
//             sensorData.lux
//         );
//     }

//     // Draw the current frame
//     OledDisplay::update();
// }