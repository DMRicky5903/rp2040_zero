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

    Mode currentMode = Mode::Interactive;

    bool previousPressed = false;
    bool longPressHandled = false;

    unsigned long pressedStartTime = 0;

    //Set the duration for a long press in milliseconds
    static constexpr unsigned long LONG_PRESS_MS = 1000;

    
};

