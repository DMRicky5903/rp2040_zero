#include "OledDisplay.h"
#include "OledConfig.h"
#include "OledDraw.h"
#include "OledFont.h"

#include <math.h>
#include <string.h>

namespace {

DIYables_OLED_SSD1309 display(
    OLED_WIDTH,
    OLED_HEIGHT,
    &Wire,
    OLED_RESET
);

bool oledOK = false;

// ===================== Mode =====================

OledDisplay::Mode currentMode =
    OledDisplay::Mode::Interactive;

OledDisplay::Mode lastDrawnMode =
    OledDisplay::Mode::Interactive;

unsigned long lastStandbyUpdate = 0;

// ===================== Transition =====================

enum class TransitionState : uint8_t {
    None = 0,
    Boot = 1,
    ModeChange = 2
};

enum class BootStage : uint8_t {
    Logo = 0,
    EyesOpening = 1
};

TransitionState transitionState =
    TransitionState::Boot;

BootStage bootStage = BootStage::Logo;

unsigned long transitionStartTime = 0;
unsigned long bootStartTime = 0;

OledDisplay::Mode transitionTargetMode =
    OledDisplay::Mode::Interactive;

constexpr unsigned long BOOT_LOGO_MS = 800;
constexpr unsigned long BOOT_EYE_MS = 1000;

// ===================== Environment data =====================

char timeHHMM[6];
char timeDayMonth[12];
char timeWeekday[12];
char interactiveMessage[64];

float temperatureC = NAN;
float humidityPercent = NAN;
float pressureHpa = NAN;
float lux = NAN;

// ===================== Timed user states =====================

struct TimedValue {
    bool active = false;
    unsigned long startTime = 0;
    unsigned long duration = USER_STATE_DURATION_MS;
};

TimedValue expressionState;
TimedValue effectState;
TimedValue messageState;

// ===================== Expression pool =====================

constexpr OledDisplay::Expression EXPRESSION_POOL[] = {
    OledDisplay::Expression::Neutral,
    OledDisplay::Expression::Happy,
    OledDisplay::Expression::Surprised,
    OledDisplay::Expression::Curious,
    OledDisplay::Expression::Sleepy,
    OledDisplay::Expression::Thinking,
    OledDisplay::Expression::Sad,
    OledDisplay::Expression::Angry,
    OledDisplay::Expression::Dizzy,
    OledDisplay::Expression::Proud,
    OledDisplay::Expression::Cool
};

constexpr uint8_t EXPRESSION_POOL_SIZE =
    sizeof(EXPRESSION_POOL) /
    sizeof(EXPRESSION_POOL[0]);

OledDisplay::Expression autoExpression =
    OledDisplay::Expression::Neutral;

OledDisplay::Expression manualExpression =
    OledDisplay::Expression::Neutral;

unsigned long nextAutoExpressionTime = 0;
uint8_t lastAutoExpressionIndex = 0;

// ===================== Manual effect =====================

OledDisplay::Effect manualEffect =
    OledDisplay::Effect::None;

bool effectOnLeftSide = false;

// ===================== Eye animation =====================

enum class BlinkState : uint8_t {
    Open = 0,
    Closing = 1,
    Closed = 2,
    Opening = 3
};

BlinkState blinkState = BlinkState::Open;
unsigned long blinkStateTime = 0;

constexpr unsigned long BLINK_CLOSE_MS = 60;
constexpr unsigned long BLINK_TRANSITION_MS = 60;

struct EyeLayoutInfo {
    int leftEyeX;
    int rightEyeX;
    int eyeY;
    bool effectOnLeft;
};

int8_t offsetX = 0;
int8_t offsetY = 0;
unsigned long lastEyeUpdateTime = 0;

// ===================== Helpers =====================

void copyString(
    char* dest,
    size_t destSize,
    const char* src
) {
    if (src == nullptr) {
        src = "";
    }

    strncpy(dest, src, destSize - 1);
    dest[destSize - 1] = '\0';
}

void startTimedValue(
    TimedValue& value,
    unsigned long durationMs
) {
    value.active = true;
    value.startTime = millis();
    value.duration = durationMs;
}

bool updateTimedValue(
    TimedValue& value,
    unsigned long now
) {
    if (!value.active) {
        return false;
    }

    if (now - value.startTime >= value.duration) {
        value.active = false;
        return true;
    }

    return false;
}

void clearTimedValue(TimedValue& value) {
    value.active = false;
    value.startTime = 0;
}

void clearUserStates() {
    clearTimedValue(expressionState);
    clearTimedValue(effectState);
    clearTimedValue(messageState);

    manualExpression =
        OledDisplay::Expression::Neutral;

    manualEffect =
        OledDisplay::Effect::None;

    interactiveMessage[0] = '\0';
}

OledDisplay::Expression getActiveExpression() {
    if (expressionState.active) {
        return manualExpression;
    }

    return autoExpression;
}

OledDisplay::Effect getActiveEffect() {
    if (effectState.active) {
        return manualEffect;
    }

    return OledDisplay::Effect::None;
}

EyeLayoutInfo getEyeLayoutInfo(
    bool effectActive,
    bool effectOnLeft
) {
    if (effectActive && effectOnLeft) {
        // 特效在左，眼睛偏右。
        return { 46, 98, 32, true };
    }

    if (effectActive && !effectOnLeft) {
        // 特效在右，眼睛偏左。
        return { 30, 82, 32, false };
    }

    // 沒有特效：真正置中。
    return { 38, 90, 32, false };
}

// ===================== Auto expression =====================

void scheduleNextAutoExpression() {
    nextAutoExpressionTime =
        millis() + random(
            AUTO_EXPRESSION_MIN_MS,
            AUTO_EXPRESSION_MAX_MS + 1
        );
}

void updateAutoExpression() {
    const unsigned long now = millis();

    if (now < nextAutoExpressionTime) {
        return;
    }

    uint8_t index = 0;

    do {
        index = random(0, EXPRESSION_POOL_SIZE);
    } while (
        index == lastAutoExpressionIndex &&
        EXPRESSION_POOL_SIZE > 1
    );

    lastAutoExpressionIndex = index;
    autoExpression = EXPRESSION_POOL[index];

    scheduleNextAutoExpression();
}

// ===================== Eye size =====================

void applyExpressionToEyes(
    OledDisplay::Expression expression,
    int& eyeWidth,
    int& eyeHeight,
    int& eyeRadius
) {
    switch (expression) {
        case OledDisplay::Expression::Happy:
            eyeWidth = 36;
            eyeHeight = 20;
            eyeRadius = 9;
            break;

        case OledDisplay::Expression::Surprised:
            eyeWidth = 42;
            eyeHeight = 34;
            eyeRadius = 15;
            break;

        case OledDisplay::Expression::Curious:
            eyeWidth = 32;
            eyeHeight = 29;
            eyeRadius = 11;
            break;

        case OledDisplay::Expression::Sleepy:
            eyeWidth = 36;
            eyeHeight = 13;
            eyeRadius = 6;
            break;

        case OledDisplay::Expression::Thinking:
            eyeWidth = 34;
            eyeHeight = 23;
            eyeRadius = 9;
            break;

        case OledDisplay::Expression::Sad:
            eyeWidth = 36;
            eyeHeight = 18;
            eyeRadius = 8;
            break;

        case OledDisplay::Expression::Angry:
            eyeWidth = 36;
            eyeHeight = 15;
            eyeRadius = 5;
            break;

        case OledDisplay::Expression::Dizzy:
            eyeWidth = 34;
            eyeHeight = 25;
            eyeRadius = 10;
            break;

        case OledDisplay::Expression::Proud:
            eyeWidth = 30;
            eyeHeight = 18;
            eyeRadius = 8;
            break;

        case OledDisplay::Expression::Cool:
            eyeWidth = 34;
            eyeHeight = 25;
            eyeRadius = 10;
            break;

        case OledDisplay::Expression::Neutral:
        default:
            eyeWidth = 36;
            eyeHeight = 27;
            eyeRadius = 10;
            break;
    }
}

// ===================== Blink =====================

void updateBlink(unsigned long now) {
    switch (blinkState) {
        case BlinkState::Open:
            if (now - blinkStateTime >= BLINK_INTERVAL_MS) {
                blinkState = BlinkState::Closing;
                blinkStateTime = now;
            }
            break;

        case BlinkState::Closing:
            if (now - blinkStateTime >= BLINK_TRANSITION_MS) {
                blinkState = BlinkState::Closed;
                blinkStateTime = now;
            }
            break;

        case BlinkState::Closed:
            if (now - blinkStateTime >= BLINK_CLOSE_MS) {
                blinkState = BlinkState::Opening;
                blinkStateTime = now;
            }
            break;

        case BlinkState::Opening:
            if (now - blinkStateTime >= BLINK_TRANSITION_MS) {
                blinkState = BlinkState::Open;
                blinkStateTime = now;
            }
            break;
    }
}

int getOpenPercentFromBlink() {
    switch (blinkState) {
        case BlinkState::Open:
            return 100;

        case BlinkState::Closing:
            return 50;

        case BlinkState::Closed:
            return 0;

        case BlinkState::Opening:
            return 50;
    }

    return 100;
}

// ===================== Eye rendering =====================

void drawEyes(
    unsigned long now,
    int openPercent
) {
    display.clearDisplay();

    const OledDisplay::Expression expression =
        getActiveExpression();

    const bool layoutEffectOnLeft =
        effectState.active && effectOnLeftSide;

    const EyeLayoutInfo info =
        getEyeLayoutInfo(
            effectState.active,
            layoutEffectOnLeft
        );

    int eyeWidth = 36;
    int eyeHeight = 27;
    int eyeRadius = 10;

    applyExpressionToEyes(
        expression,
        eyeWidth,
        eyeHeight,
        eyeRadius
    );

    int leftPupilOffsetX = offsetX;
    int rightPupilOffsetX = offsetX;

    OledDraw::drawEye(
        display,
        info.leftEyeX,
        info.eyeY,
        eyeWidth,
        eyeHeight,
        eyeRadius,
        openPercent,
        leftPupilOffsetX,
        offsetY
    );

    OledDraw::drawEye(
        display,
        info.rightEyeX,
        info.eyeY,
        eyeWidth,
        eyeHeight,
        eyeRadius,
        openPercent,
        rightPupilOffsetX,
        offsetY
    );

    if (openPercent >= 80) {
        OledDraw::drawEffect(
            display,
            static_cast<uint8_t>(
                getActiveEffect()
            ),
            info.effectOnLeft,
            now
        );
    }

    display.display();
}

void updateEyeAnimation() {
    const unsigned long now = millis();

    updateAutoExpression();

    updateTimedValue(expressionState, now);
    updateTimedValue(effectState, now);

    updateBlink(now);

    // -------------------------------------------------
    // 一般情況：眼睛置中。
    // 特效期間：眼睛看向特效的另一邊。
    // -------------------------------------------------
    if (effectState.active) {
        if (effectOnLeftSide) {
            // 特效在左，眼睛偏右。
            offsetX = 3;
        } else {
            // 特效在右，眼睛偏左。
            offsetX = -3;
        }

        offsetY = 0;
    } else {
        offsetX = 0;
        offsetY = 0;
    }

    if (now - lastEyeUpdateTime >=
        EYE_UPDATE_INTERVAL_MS) {

        lastEyeUpdateTime = now;

        drawEyes(
            now,
            getOpenPercentFromBlink()
        );
    }
}

// ===================== Transition =====================

void updateTransition() {
    const unsigned long now = millis();

    if (transitionState ==
        TransitionState::Boot) {

        const unsigned long elapsed =
            now - bootStartTime;

        if (bootStage == BootStage::Logo) {
            const int progress =
                min(
                    100,
                    (elapsed * 100) / BOOT_LOGO_MS
                );

            OledDraw::drawCatPawLogo(
                display,
                progress
            );

            if (elapsed >= BOOT_LOGO_MS) {
                bootStage = BootStage::EyesOpening;
                bootStartTime = now;
            }

            return;
        }

        if (bootStage ==
            BootStage::EyesOpening) {

            const int progress =
                min(
                    100,
                    (elapsed * 100) / BOOT_EYE_MS
                );

            int eyeWidth = 0;
            int eyeHeight = 0;
            int eyeRadius = 0;

            applyExpressionToEyes(
                OledDisplay::Expression::Neutral,
                eyeWidth,
                eyeHeight,
                eyeRadius
            );

            OledDraw::drawBootEyes(
                display,
                progress,
                eyeWidth,
                eyeHeight,
                eyeRadius,
                offsetX,
                offsetY
            );

            if (elapsed >= BOOT_EYE_MS) {
                transitionState =
                    TransitionState::None;

                lastDrawnMode = currentMode;
            }

            return;
        }
    }

    const unsigned long elapsed =
        now - transitionStartTime;

    if (elapsed < TRANSITION_DURATION_MS) {
        const int progress =
            (elapsed * 100) /
            TRANSITION_DURATION_MS;

        const bool standbyToInteractive =
            lastDrawnMode ==
                OledDisplay::Mode::Standby &&
            transitionTargetMode ==
                OledDisplay::Mode::Interactive;

        if (standbyToInteractive) {
            if (progress < 50) {
                // 先播放開眼動畫。
                const int eyeOpen =
                    progress * 2;

                int eyeWidth = 0;
                int eyeHeight = 0;
                int eyeRadius = 0;

                applyExpressionToEyes(
                    OledDisplay::Expression::Neutral,
                    eyeWidth,
                    eyeHeight,
                    eyeRadius
                );

                OledDraw::drawBootEyes(
                    display,
                    eyeOpen,
                    eyeWidth,
                    eyeHeight,
                    eyeRadius,
                    offsetX,
                    offsetY
                );
            } else {
                // 再顯示互動模式 Logo。
                OledDraw::drawModeLogo(
                    display,
                    static_cast<uint8_t>(
                        OledDisplay::Mode::Interactive
                    )
                );
            }
        } else {
            if (progress < 50) {
                drawEyes(
                    now,
                    100 - progress * 2
                );
            } else {
                OledDraw::drawModeLogo(
                    display,
                    static_cast<uint8_t>(
                        transitionTargetMode
                    )
                );
            }
        }

        return;
    }

    transitionState = TransitionState::None;
    lastDrawnMode = currentMode;
}

// ===================== Current mode =====================

void drawStandbyPage() {
    if (messageState.active) {
        OledDraw::drawStandbyMessage(
            display,
            interactiveMessage
        );

        return;
    }

    OledDraw::drawStandby(
        display,
        timeHHMM,
        timeDayMonth,
        timeWeekday,
        temperatureC,
        humidityPercent,
        pressureHpa,
        lux
    );
}

void drawCurrentMode() {
    switch (currentMode) {
        case OledDisplay::Mode::Standby:
            drawStandbyPage();
            break;

        case OledDisplay::Mode::Interactive:
        case OledDisplay::Mode::Explore:
            updateEyeAnimation();
            break;
    }
}

}  // namespace

namespace OledDisplay {

void begin() {
    oledOK = display.begin(
        SSD1309_SWITCHCAPVCC,
        OLED_ADDRESS
    );

    if (!oledOK) {
        Serial.println("OLED initialization failed");
        return;
    }

    OledFont::setMissingGlyphCallback(
        OledDraw::drawMissingGlyphEye
    );

#ifdef ESP32
    randomSeed(esp_random());
#else
    randomSeed(analogRead(A0));
#endif

    const unsigned long now = millis();

    currentMode = Mode::Interactive;
    lastDrawnMode = Mode::Interactive;

    autoExpression = EXPRESSION_POOL[0];
    manualExpression = Expression::Neutral;

    copyString(timeHHMM, sizeof(timeHHMM), "--:--");
    copyString(timeDayMonth, sizeof(timeDayMonth), "-- --");
    copyString(timeWeekday, sizeof(timeWeekday), "---");
    interactiveMessage[0] = '\0';

    clearUserStates();

    scheduleNextAutoExpression();

    offsetX = 0;
    offsetY = 0;
    blinkState = BlinkState::Open;
    blinkStateTime = now;

    bootStage = BootStage::Logo;
    bootStartTime = now;

    transitionState = TransitionState::Boot;
    transitionTargetMode = Mode::Interactive;
}

void setMode(Mode newMode) {
    if (newMode == currentMode) {
        return;
    }

    currentMode = newMode;
    lastStandbyUpdate = 0;

    clearUserStates();

    transitionState = TransitionState::ModeChange;
    transitionStartTime = millis();
    transitionTargetMode = currentMode;
}

Mode getMode() {
    return currentMode;
}

void setEnvironmentData(
    const char* newTimeHHMM,
    const char* newTimeDayMonth,
    const char* newTimeWeekday,
    float newTemperatureC,
    float newHumidityPercent,
    float newPressureHpa,
    float newLux
) {
    copyString(timeHHMM, sizeof(timeHHMM), newTimeHHMM);
    copyString(timeDayMonth, sizeof(timeDayMonth), newTimeDayMonth);
    copyString(timeWeekday, sizeof(timeWeekday), newTimeWeekday);

    temperatureC = newTemperatureC;
    humidityPercent = newHumidityPercent;
    pressureHpa = newPressureHpa;
    lux = newLux;
}

void setExpression(
    Expression expression,
    unsigned long durationMs
) {
    if (currentMode != Mode::Interactive &&
        currentMode != Mode::Explore) {

        return;
    }

    manualExpression = expression;

    startTimedValue(
        expressionState,
        durationMs
    );
}

void setEffect(
    Effect effect,
    unsigned long durationMs
) {
    if (currentMode != Mode::Interactive &&
        currentMode != Mode::Explore) {

        return;
    }

    manualEffect = effect;

    startTimedValue(
        effectState,
        durationMs
    );

    effectOnLeftSide = random(0, 2) == 0;
}

void showMessage(
    const char* message,
    unsigned long durationMs
) {
    if (currentMode != Mode::Standby) {
        return;
    }

    copyString(
        interactiveMessage,
        sizeof(interactiveMessage),
        message
    );

    startTimedValue(
        messageState,
        durationMs
    );

    lastStandbyUpdate = 0;
}

void update() {
    if (!oledOK) {
        return;
    }

    if (transitionState !=
        TransitionState::None) {

        updateTransition();
        return;
    }

    const unsigned long now = millis();

    const bool modeChanged =
        currentMode != lastDrawnMode;

    if (currentMode == Mode::Standby) {
        const bool messageExpired =
            updateTimedValue(
                messageState,
                now
            );

        if (modeChanged ||
            messageExpired ||
            now - lastStandbyUpdate >=
                STANDBY_UPDATE_INTERVAL_MS) {

            lastStandbyUpdate = now;
            drawCurrentMode();
        }

        return;
    }

    drawCurrentMode();
}

bool isReady() {
    return oledOK;
}

}  // namespace OledDisplay