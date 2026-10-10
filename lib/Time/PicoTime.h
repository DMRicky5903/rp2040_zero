#pragma once

#include <Arduino.h>

class PicoTime {
public:
    PicoTime();

    // 初始時間
    // weekday: 0 = Sunday, 1 = Monday, ..., 6 = Saturday
    void begin(
        uint16_t year,
        uint8_t month,
        uint8_t day,
        uint8_t weekday,
        uint8_t hour,
        uint8_t minute,
        uint8_t second
    );

    // 讀取目前時間
    String getHHMM();
    String getDayMonth();
    String getWeekday();
    String getDateTime();

private:
    bool initialized;
};

extern PicoTime Time;

// #include <Arduino.h>
// #include <PicoTime.h>

// void setup() {
//     Serial.begin(115200);

//     // 開機時設定初始時間
//     // 年, 月, 日, 星期, 時, 分, 秒
//     // 2 = Tuesday
//     Time.begin(2026, 10, 6, 2, 14, 30, 0);

//     Serial.println("RTC initial time set.");
// }

// void loop() {
//     // 每隔 10 秒執行一次
//     delay(10000);

//     Serial.print("Current time: ");
//     Serial.println(Time.getHHMMSS());

//     Serial.print("Current date: ");
//     Serial.println(Time.getDateTime());

//     Serial.print("Weekday: ");
//     Serial.println(Time.getWeekday());

//     Serial.println("----------------------");
// }