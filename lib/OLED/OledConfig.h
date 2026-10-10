#pragma once

// -------------------------
// OLED hardware
// -------------------------
#define OLED_WIDTH 128
#define OLED_HEIGHT 64
#define OLED_ADDRESS 0x3C
#define OLED_RESET -1

// -------------------------
// OLED timing
// -------------------------
#define STANDBY_UPDATE_INTERVAL_MS 500
#define EYE_UPDATE_INTERVAL_MS 120
#define EXPRESSION_INTERVAL_MS 4000
#define BLINK_INTERVAL_MS 3000
#define BLINK_DURATION_MS 180

//#include <Arduino.h>
// #include <SensorData.h>
// #include <OledDisplay.h>
// #include <PicoTime.h>

// uint8_t displayMode = 0;

// void setup() {
//     Serial.begin(115200);

//     Time.begin(2026, 10, 6, 2, 14, 30, 0);

//     Sensors::begin();
//     OledDisplay::begin();
// }

// void loop() {
//     SensorData sensorData;

//     Sensors::readAll(sensorData);

//     OledDisplay::setEnvironmentData(
//         Time.getHHMM(),
//         sensorData.temperature,
//         sensorData.humidity,
//         sensorData.bmePressure,
//         sensorData.lux
//     );

//     OledDisplay::setMode(0);
//     OledDisplay::update();

//     // 之後可改變 displayMode：
//     // 0 = Standby
//     // 1 = Interactive
//     // 2 = Explore
// }