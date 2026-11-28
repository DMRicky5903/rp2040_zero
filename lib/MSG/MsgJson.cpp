#include "MsgJson.h"

namespace MSG {

namespace {

constexpr size_t RX_BUFFER_SIZE = 512;
constexpr unsigned long STATE_INTERVAL_MS = 500;

Stream* pcSerial = nullptr;
CommandHandler commandHandler = nullptr;

char rxBuffer[RX_BUFFER_SIZE];
size_t rxLength = 0;

bool discardLine = false;

unsigned long lastStateTime = 0;

const char* actionName(Motion::Action action) {
    switch (action) {
        case Motion::Action::Idle:
            return "Idle";

        case Motion::Action::Forward:
            return "Forward";

        case Motion::Action::Backward:
            return "Backward";

        case Motion::Action::TurnLeft:
            return "TurnLeft";

        case Motion::Action::TurnRight:
            return "TurnRight";

        case Motion::Action::MoveToPosition:
            return "MoveToPosition";

        default:
            return "Unknown";
    }
}

void sendDocument(const JsonDocument& doc) {
    if (pcSerial == nullptr) {
        return;
    }

    serializeJson(doc, *pcSerial);
    pcSerial->write('\n');
}

void processLine() {
    if (
        rxLength == 0 ||
        commandHandler == nullptr
    ) {
        return;
    }

    JsonDocument doc;

    DeserializationError result = deserializeJson(
        doc,
        rxBuffer,
        rxLength
    );

    if (result || !doc.is<JsonObject>()) {
        return;
    }

    commandHandler(doc.as<JsonObjectConst>());
}

void addWheelState(
    JsonObject output,
    const Motion::MotorState& state
) {
    output["action"] = actionName(state.action);
    output["active"] = state.active;
    output["durationMs"] = state.durationMs;
    output["remainingMs"] = state.remainingMs;
}

void addGimbalState(
    JsonObject output,
    const Motion::MotorState& state
) {
    output["action"] = actionName(state.action);
    output["active"] = state.active;
    output["targetPosition"] = state.targetPosition;
    output["currentPosition"] = state.currentPosition;
}

}

void begin(
    Stream& serial,
    CommandHandler handler
) {
    pcSerial = &serial;
    commandHandler = handler;

    rxLength = 0;
    discardLine = false;

    lastStateTime = millis();
}

void update() {
    if (pcSerial == nullptr) {
        return;
    }

    while (pcSerial->available() > 0) {
        int received = pcSerial->read();

        if (received < 0) {
            break;
        }

        char character = static_cast<char>(received);

        // 同时接受 LF 和 CRLF 行尾。
        if (character == '\r') {
            continue;
        }

        if (character == '\n') {
            if (!discardLine) {
                processLine();
            }

            rxLength = 0;
            discardLine = false;
            continue;
        }

        if (discardLine) {
            continue;
        }

        if (rxLength >= RX_BUFFER_SIZE - 1) {
            rxLength = 0;
            discardLine = true;
            continue;
        }

        rxBuffer[rxLength++] = character;
        rxBuffer[rxLength] = '\0';
    }
}

bool stateDue() {
    if (pcSerial == nullptr) {
        return false;
    }

    unsigned long now = millis();

    if (now - lastStateTime < STATE_INTERVAL_MS) {
        return false;
    }

    lastStateTime = now;
    return true;
}



void sendMotorState(
    const Motion::MotorState& wheel,
    const Motion::MotorState& wheels,
    const Motion::MotorState& gimbal
) {
    JsonDocument doc;

    JsonObject motor =
        doc["state"]["motor"].to<JsonObject>();

    addWheelState(
        motor["wheel"].to<JsonObject>(),
        wheel
    );

    addWheelState(
        motor["wheels"].to<JsonObject>(),
        wheels
    );

    addGimbalState(
        motor["gimbal"].to<JsonObject>(),
        gimbal
    );

    sendDocument(doc);
}

void sendModeState(const char* mode) {
    JsonDocument doc;

    doc["state"]["mode"] = mode;

    sendDocument(doc);
}

void sendSensorState(const SensorData& data) {
    JsonDocument doc;

    JsonObject output =
        doc["state"]["sensorData"].to<JsonObject>();

    // Environment
    output["temperature"] = data.temperature;
    output["humidity"] = data.humidity;
    output["bmePressure"] = data.bmePressure;

    // Light
    output["lux"] = data.lux;

    // IMU
    output["accelX"] = data.accelX;
    output["accelY"] = data.accelY;
    output["accelZ"] = data.accelZ;

    output["gyroX"] = data.gyroX;
    output["gyroY"] = data.gyroY;
    output["gyroZ"] = data.gyroZ;

    output["accelMagnitude"] = data.accelMagnitude;
    output["gyroMagnitude"] = data.gyroMagnitude;
    output["gyroZDps"] = data.gyroZDps;

    output["rollDeg"] = data.rollDeg;
    output["pitchDeg"] = data.pitchDeg;

    output["isMoving"] = data.isMoving;
    output["isTurning"] = data.isTurning;

    // Ultrasonic
    output["obstacleDistanceCm"] =
        data.obstacleDistanceCm;

    // Sound
    output["soundAnalog"] = data.soundAnalog;
    output["clapDetected"] = data.clapDetected;

    // Pressure
    output["pressureAnalog"] = data.pressureAnalog;
    output["pressurePressed"] = data.pressurePressed;

    sendDocument(doc);
}

}