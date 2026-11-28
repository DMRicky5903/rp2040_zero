#include <Arduino.h>
#include <ArduinoJson.h>

#include <SensorData.h>
#include <OledDisplay.h>
#include <PicoTime.h>
#include <ModeController.h>

#include <MotionMotor.h>
#include <MsgJson.h>

// =====================================================
// Mode controller
// =====================================================

ModeController modeController;

// =====================================================
// Motors
// =====================================================

Motion::WheelController wheels;
Motion::GimbalController gimbal1;
Motion::GimbalController gimbal2;

// =====================================================
// Test-only looping effects
// =====================================================

constexpr unsigned long EFFECT_CYCLE_INTERVAL_MS = 4000;
constexpr unsigned long EFFECT_DURATION_MS = 3000;

unsigned long lastEffectCycleTime = 0;
uint8_t currentEffectIndex = 0;

constexpr OledDisplay::Effect TEST_EFFECTS[] = {
    OledDisplay::Effect::Heart,
    OledDisplay::Effect::MusicNote,
    OledDisplay::Effect::LightBulb,
    OledDisplay::Effect::Exclamation,
    OledDisplay::Effect::Sparkle,
    OledDisplay::Effect::Zzz,
    OledDisplay::Effect::AngryMark,
    OledDisplay::Effect::Spin,
    OledDisplay::Effect::Rain,
    OledDisplay::Effect::Bubble
};

constexpr uint8_t TEST_EFFECT_COUNT =
    sizeof(TEST_EFFECTS) /
    sizeof(TEST_EFFECTS[0]);

void updateLoopingTestEffect() {
    const unsigned long now = millis();

    if (now - lastEffectCycleTime <
        EFFECT_CYCLE_INTERVAL_MS) {
        return;
    }

    lastEffectCycleTime = now;

    OledDisplay::setEffect(
        TEST_EFFECTS[currentEffectIndex],
        EFFECT_DURATION_MS
    );

    currentEffectIndex++;

    if (currentEffectIndex >= TEST_EFFECT_COUNT) {
        currentEffectIndex = 0;
    }
}

// =====================================================
// Test-only repeating message
// =====================================================

constexpr unsigned long MESSAGE_INTERVAL_MS = 10000;
constexpr unsigned long MESSAGE_DURATION_MS = 5000;

unsigned long lastMessageTime = 0;

void updateRepeatingMessage() {
    const unsigned long now = millis();

    if (now - lastMessageTime <
        MESSAGE_INTERVAL_MS) {
        return;
    }

    lastMessageTime = now;

    OledDisplay::showMessage(
        "準備瞓準備瞓準備瞓準備瞓準備瞓準備瞓準備瞓準備瞓準備瞓",
        MESSAGE_DURATION_MS
    );
}

// =====================================================
// Mode name
// =====================================================

const char* modeName(uint8_t modeValue) {
    switch (modeValue) {
        case 0:
            return "Standby";

        case 1:
            return "Interactive";

        case 2:
            return "Explore";

        default:
            return "Unknown";
    }
}

// =====================================================
// JSON command handler
// =====================================================

void handleCommand(JsonObjectConst command) {
    const char* cmd = command["cmd"] | "";

    // -------------------------------------------------
    // Time.begin
    // 可在任何 mode 執行。
    // 可重複執行，用來重新對齊時間。
    // -------------------------------------------------
    if (strcmp(cmd, "Time.begin") == 0) {
        Time.begin(
            command["year"].as<uint16_t>(),
            command["month"].as<uint8_t>(),
            command["day"].as<uint8_t>(),
            command["weekday"].as<uint8_t>(),
            command["hour"].as<uint8_t>(),
            command["minute"].as<uint8_t>(),
            command["second"].as<uint8_t>()
        );

        return;
    }

    // -------------------------------------------------
    // OledDisplay.showMessage
    // 只在 mode 0 有效。
    // -------------------------------------------------
    if (
        strcmp(cmd, "OledDisplay.showMessage") == 0
    ) {
        if (modeController.getModeValue() != 0) {
            return;
        }

        const char* message =
            command["message"] | "";

        OledDisplay::showMessage(message);

        return;
    }

    // -------------------------------------------------
    // Motor commands
    // 只在 mode 2 有效。
    // JSON 有問題時直接忽略。
    // -------------------------------------------------
    const uint8_t currentMode =
        modeController.getModeValue();

    if (currentMode != 2) {
        return;
    }

    if (strcmp(cmd, "wheels.forward") == 0) {
        wheels.forward(
            command["durationMs"].as<uint32_t>()
        );
    }
    else if (strcmp(cmd, "wheels.backward") == 0) {
        wheels.backward(
            command["durationMs"].as<uint32_t>()
        );
    }
    else if (strcmp(cmd, "wheels.turnLeft") == 0) {
        wheels.turnLeft(
            command["durationMs"].as<uint32_t>()
        );
    }
    else if (strcmp(cmd, "wheels.turnRight") == 0) {
        wheels.turnRight(
            command["durationMs"].as<uint32_t>()
        );
    }
    else if (strcmp(cmd, "wheels.stop") == 0) {
        wheels.stop();
    }
    else if (strcmp(cmd, "gimbal1.moveTo") == 0) {
        gimbal1.moveTo(
            command["position"].as<uint16_t>()
        );
    }
    else if (strcmp(cmd, "gimbal2.moveTo") == 0) {
        gimbal2.moveTo(
            command["position"].as<uint16_t>()
        );
    }
}

// =====================================================
// Setup
// =====================================================

void setup() {
    Serial.begin(115200);

    // Serial2.setTX(8);
    // Serial2.setTX(9);
    // Serial2.begin(115200);

    Motion::begin();

    // 建立三個馬達裝置，ID 不可重複。
    wheels = Motion::WheelController::dual(0, 1);
    gimbal1 = Motion::GimbalController::single(10);
    gimbal2 = Motion::GimbalController::single(11);
    
    Time.begin(
        2026,
        1,
        1,
        1,
        1,
        1,
        0
    );

    Sensors::begin();
    OledDisplay::begin();
    modeController.begin();
    MSG::begin(Serial, handleCommand);

    lastEffectCycleTime = millis();
    lastMessageTime = millis();
}

// =====================================================
// Main loop
// =====================================================

void loop() {
    SensorData sensorData;

    // 接收電腦 JSON，並執行 handleCommand()。
    MSG::update();

    // 讀取所有感測器。
    Sensors::readAll(sensorData);

    // -------------------------------------------------
    // 1. 長按壓力感測器切換 OLED mode
    // -------------------------------------------------
    modeController.update(sensorData.pressurePressed);

    const uint8_t displayMode =
        modeController.getModeValue();

    // OLED 會根據 mode 顯示自己的內容。
    OledDisplay::setMode(
        static_cast<OledDisplay::Mode>(displayMode)
    );

    // -------------------------------------------------
    // 2. Mode 1：測試特效與訊息
    // -------------------------------------------------
    if (displayMode == 1) {
        updateLoopingTestEffect();
        // if(sensorData.clapDetected=true){
        //     OledDisplay::setEffect(OledDisplay::Effect::MusicNote);
        // }
        // if(sensorData.pressurePressed=true){
        //     OledDisplay::setEffect(OledDisplay::Effect::Heart);
        //     OledDisplay::setEffect(OledDisplay::Effect::Sparkle);

        // }
        // if(sensorData.obstacleDistanceCm<=10){
        //     OledDisplay::setEffect(OledDisplay::Effect::Spin);

        // }
        // if(sensorData.isMoving){
        //     OledDisplay::setEffect(OledDisplay::Effect::Rain);

        // }
        // if(sensorData.isTurning){
        //     OledDisplay::setEffect(OledDisplay::Effect::Bubble);

        // }

    }

    // -------------------------------------------------
    // 3. Mode 0：OLED 環境資料
    // -------------------------------------------------
    if (displayMode == 0) {
        OledDisplay::setEnvironmentData(
            Time.getHHMM().c_str(),
            Time.getDayMonth().c_str(),
            Time.getWeekday().c_str(),
            sensorData.temperature,
            sensorData.humidity,
            sensorData.bmePressure,
            sensorData.lux
        );
        updateRepeatingMessage();
    }

    // -------------------------------------------------
    // 4. Mode 2：持續更新馬達
    // -------------------------------------------------
    if (displayMode == 2) {
        wheels.update();
    }

    // -------------------------------------------------
    // 5. 每 500 ms 發送狀態
    // -------------------------------------------------
    if (MSG::stateDue()) {
        if (displayMode == 2) {
            MSG::sendMotorState(
                    wheels.state(),
                    gimbal1.state(),
                    gimbal2.state()
                );

            MSG::sendSensorState(sensorData);
        }
        if (displayMode == 0) {
            MSG::sendSensorState(sensorData);
        }
    }

    // -------------------------------------------------
    // 6. Mode 切換時，發送一次 mode JSON
    // -------------------------------------------------
    static uint8_t lastReportedMode = 255;

if (displayMode != lastReportedMode) {
    if (lastReportedMode == 2) {
        wheels.stop();
        gimbal1.moveTo(1500);
        gimbal2.moveTo(1500);
    }

    lastReportedMode = displayMode;

    MSG::sendModeState(
        modeName(displayMode)
    );
}

    // -------------------------------------------------
    // 7. 更新 OLED 畫面
    // -------------------------------------------------
    OledDisplay::update();
}