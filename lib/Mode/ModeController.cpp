#include "ModeController.h"

void ModeController::begin() {
    currentMode = Mode::Interactive;
    previousPressed = false;
    longPressHandled = false;
    pressedStartTime = 0;
}

void ModeController::update(bool pressurePressed) {
    const unsigned long now = millis();

    // 偵測剛開始按壓
    if (pressurePressed && !previousPressed) {
        pressedStartTime = now;
        longPressHandled = false;
    }

    // 偵測剛剛放開
    if (!pressurePressed && previousPressed) {
        pressedStartTime = 0;
        longPressHandled = false;
    }

    // 持續按壓超過指定時間，只切換一次
    if (pressurePressed &&
        !longPressHandled &&
        (now - pressedStartTime >= LONG_PRESS_MS)) {

        switchToNextMode();
        longPressHandled = true;
    }

    previousPressed = pressurePressed;
}

void ModeController::switchToNextMode() {
    switch (currentMode) {
        case Mode::Standby:
            currentMode = Mode::Interactive;
            break;

        case Mode::Interactive:
            currentMode = Mode::Explore;
            break;

        case Mode::Explore:
            currentMode = Mode::Standby;
            break;
    }
}

ModeController::Mode ModeController::getMode() const {
    return currentMode;
}

uint8_t ModeController::getModeValue() const {
    return static_cast<uint8_t>(currentMode);
}