#pragma once

#include <Arduino.h>

namespace Motion::Config {

// =====================================================
// UART
// =====================================================

constexpr uint8_t MOTOR_SERIAL_TX_PIN = 13;
constexpr uint8_t MOTOR_SERIAL_RX_PIN = 14;
constexpr uint32_t MOTOR_SERIAL_BAUD = 115200;

// =====================================================
// Wheel
// =====================================================

constexpr uint16_t WHEEL_START_COMMAND_T = 1000;
constexpr int WHEEL_STOP_SPEED = 1500;

constexpr int WHEEL_FORWARD_LEFT_SPEED = 2200;
constexpr int WHEEL_FORWARD_RIGHT_SPEED = 800;

constexpr int WHEEL_BACKWARD_LEFT_SPEED = 800;
constexpr int WHEEL_BACKWARD_RIGHT_SPEED = 2200;

constexpr int WHEEL_TURN_LEFT_LEFT_SPEED = 800;
constexpr int WHEEL_TURN_LEFT_RIGHT_SPEED = 800;

constexpr int WHEEL_TURN_RIGHT_LEFT_SPEED = 2200;
constexpr int WHEEL_TURN_RIGHT_RIGHT_SPEED = 2200;

// =====================================================
// Gimbal
// =====================================================

// Application-level safe range.
constexpr uint16_t GIMBAL_MIN_POSITION = 500;
constexpr uint16_t GIMBAL_MAX_POSITION = 2500;

constexpr uint16_t GIMBAL_CENTER_POSITION = 1500;

// Motor2 target = 3000 - Motor1 logical target.
constexpr uint16_t GIMBAL_MIRROR_TOTAL = 3000;

// All gimbal position commands use T3000 internally.
constexpr uint32_t GIMBAL_MOVE_DURATION_MS = 1000;

// PRAD position within +/-30 of target is treated as reached.
constexpr uint16_t GIMBAL_POSITION_TOLERANCE = 30;

}

// #include <Arduino.h>

// #include <MotionMotor.h>

// Motion::GimbalController gimbal;

// constexpr uint32_t POSITION_REFRESH_INTERVAL_MS = 200;
// constexpr uint32_t MOVE_TIMEOUT_MS = 15000;

// // =====================================================
// // State display
// // =====================================================

// const char* actionName(Motion::Action action) {
//     switch (action) {
//         case Motion::Action::Idle:
//             return "Idle";

//         case Motion::Action::Forward:
//             return "Forward";

//         case Motion::Action::Backward:
//             return "Backward";

//         case Motion::Action::TurnLeft:
//             return "TurnLeft";

//         case Motion::Action::TurnRight:
//             return "TurnRight";

//         case Motion::Action::MoveToPosition:
//             return "MoveToPosition";

//         default:
//             return "Unknown";
//     }
// }

// const char* motionTypeName(Motion::MotionType type) {
//     switch (type) {
//         case Motion::MotionType::None:
//             return "None";

//         case Motion::MotionType::Timed:
//             return "Timed";

//         case Motion::MotionType::Position:
//             return "Position";

//         default:
//             return "Unknown";
//     }
// }

// void printGimbalState(
//     const char* label,
//     Motion::GimbalController& controller,
//     bool feedbackSuccess
// ) {
//     Motion::MotorState state = controller.state();

//     Serial.print(label);

//     Serial.print(": type=");
//     Serial.print(motionTypeName(state.type));

//     Serial.print(", action=");
//     Serial.print(actionName(state.action));

//     Serial.print(", active=");
//     Serial.print(state.active ? "true" : "false");

//     Serial.print(", targetPosition=");
//     Serial.print(state.targetPosition);

//     Serial.print(", currentPosition=");
//     Serial.print(state.currentPosition);

//     Serial.print(", PRAD=");
//     Serial.println(
//         feedbackSuccess
//             ? "ok"
//             : "failed"
//     );
// }

// // =====================================================
// // Feedback wait
// // =====================================================

// bool waitUntilGimbalFinished(
//     Motion::GimbalController& controller,
//     uint32_t timeoutMs = MOVE_TIMEOUT_MS
// ) {
//     unsigned long startTime = millis();
//     unsigned long lastRefreshTime = 0;

//     while (millis() - startTime < timeoutMs) {
//         if (
//             millis() - lastRefreshTime >=
//             POSITION_REFRESH_INTERVAL_MS
//         ) {
//             lastRefreshTime = millis();

//             bool readSuccess = controller.refreshPosition();

//             printGimbalState(
//                 "Gimbal state",
//                 controller,
//                 readSuccess
//             );

//             Motion::MotorState state = controller.state();

//             if (readSuccess && !state.active) {
//                 return true;
//             }
//         }

//         yield();
//     }

//     return false;
// }

// // =====================================================
// // One move test
// // =====================================================

// void testMoveTo(uint16_t targetPosition) {
//     Serial.println();
//     Serial.print("========================================");
//     Serial.println();

//     Serial.print("Command: gimbal.moveTo(");
//     Serial.print(targetPosition);
//     Serial.println(")");

//     // Library internally sends:
//     // motor 000 -> Ptarget T3000
//     // motor 001 -> P(3000 - target) T3000
//     gimbal.moveTo(targetPosition);

//     // Command is sent, but currentPosition still represents
//     // the last PRAD feedback until refreshPosition() runs.
//     printGimbalState(
//         "After command",
//         gimbal,
//         true
//     );

//     bool reached = waitUntilGimbalFinished(gimbal);

//     Serial.println();

//     if (reached) {
//         Serial.println("Result: target reached");
//     } else {
//         Serial.println("Result: timeout, target not reached");
//     }

//     bool finalReadSuccess = gimbal.refreshPosition();

//     printGimbalState(
//         "Final state",
//         gimbal,
//         finalReadSuccess
//     );

//     Serial.print("========================================");
//     Serial.println();

//     delay(1000);
// }

// // =====================================================
// // Setup
// // =====================================================

// void setup() {
//     Serial.begin(115200);

//     delay(1500);

//     Serial.println();
//     Serial.println("========================================");
//     Serial.println("Dual gimbal state test");
//     Serial.println("Motor IDs: 000 and 001");
//     Serial.println("========================================");

//     Motion::begin();

//     // =====================================================
//     // Bind motors 000 and 001 as dual gimbal.
//     // Constructor sends:
//     // #000PMOD1!
//     // #001PMOD1!
//     // #000P1500T3000!
//     // #001P1500T3000!
//     // =====================================================

//     gimbal = Motion::GimbalController::single(0);

//     if (!gimbal.isBound()) {
//         Serial.println("ERROR: gimbal bind failed");

//         while (true) {
//             delay(1000);
//         }
//     }

//     Serial.println("Gimbal bound");
//     Serial.println("Initial center command sent");

//     // center() 已送出，但必须通过 PRAD 验证是否实际到位。
//     Serial.println();
//     Serial.println("Checking initial center position...");

//     bool centerReached = waitUntilGimbalFinished(gimbal);

//     Serial.println();

//     if (centerReached) {
//         Serial.println("Initial center reached");
//     } else {
//         Serial.println("Initial center timeout");
//     }

//     bool initialReadSuccess = gimbal.refreshPosition();

//     printGimbalState(
//         "Initial state",
//         gimbal,
//         initialReadSuccess
//     );

//     delay(1000);

//     // =====================================================
//     // Move tests
//     // =====================================================

//     testMoveTo(1800);

//     testMoveTo(1200);

//     testMoveTo(1500);

//     // =====================================================
//     // Release
//     // =====================================================

//     Serial.println();
//     Serial.println("Releasing gimbal");

//     gimbal.release();

//     Serial.print("isBound after release: ");
//     Serial.println(
//         gimbal.isBound()
//             ? "true"
//             : "false"
//     );

//     Serial.println();
//     Serial.println("Gimbal state test finished");
// }

// void loop() {
//     delay(10);
// }



// ==========================================================================================================



// #include <Arduino.h>

// #include <MotionMotor.h>

// Motion::WheelController wheels;

// constexpr uint32_t STATE_PRINT_INTERVAL_MS = 200;

// // =====================================================
// // State display
// // =====================================================

// const char* actionName(Motion::Action action) {
//     switch (action) {
//         case Motion::Action::Idle:
//             return "Idle";

//         case Motion::Action::Forward:
//             return "Forward";

//         case Motion::Action::Backward:
//             return "Backward";

//         case Motion::Action::TurnLeft:
//             return "TurnLeft";

//         case Motion::Action::TurnRight:
//             return "TurnRight";

//         case Motion::Action::MoveToPosition:
//             return "MoveToPosition";

//         default:
//             return "Unknown";
//     }
// }

// const char* motionTypeName(Motion::MotionType type) {
//     switch (type) {
//         case Motion::MotionType::None:
//             return "None";

//         case Motion::MotionType::Timed:
//             return "Timed";

//         case Motion::MotionType::Position:
//             return "Position";

//         default:
//             return "Unknown";
//     }
// }

// void printWheelState(
//     const char* label,
//     Motion::WheelController& controller
// ) {
//     Motion::MotorState state = controller.state();

//     Serial.print(label);

//     Serial.print(": type=");
//     Serial.print(motionTypeName(state.type));

//     Serial.print(", action=");
//     Serial.print(actionName(state.action));

//     Serial.print(", active=");
//     Serial.print(state.active ? "true" : "false");

//     Serial.print(", durationMs=");
//     Serial.print(state.durationMs);

//     Serial.print(", remainingMs=");
//     Serial.println(state.remainingMs);
// }

// // =====================================================
// // Wait while wheel action runs
// // =====================================================

// void waitUntilWheelFinished(
//     Motion::WheelController& controller
// ) {
//     unsigned long lastPrintTime = 0;

//     while (controller.state().active) {
//         // WheelController's software timing must be updated.
//         controller.update();

//         if (
//             millis() - lastPrintTime >=
//             STATE_PRINT_INTERVAL_MS
//         ) {
//             lastPrintTime = millis();

//             printWheelState(
//                 "Wheel state",
//                 controller
//             );
//         }

//         yield();
//     }

//     // update() may have changed active from true to false;
//     // show the final Idle state.
//     printWheelState(
//         "Final state",
//         controller
//     );
// }

// // =====================================================
// // One wheel test
// // =====================================================

// void testForward(uint32_t durationMs) {
//     Serial.println();
//     Serial.println("========================================");

//     Serial.print("Command: wheels.forward(");
//     Serial.print(durationMs);
//     Serial.println(")");

//     wheels.forward(durationMs);

//     printWheelState("After command", wheels);

//     waitUntilWheelFinished(wheels);

//     Serial.println("Result: forward finished");
//     Serial.println("========================================");

//     delay(1000);
// }

// void testBackward(uint32_t durationMs) {
//     Serial.println();
//     Serial.println("========================================");

//     Serial.print("Command: wheels.backward(");
//     Serial.print(durationMs);
//     Serial.println(")");

//     wheels.backward(durationMs);

//     printWheelState("After command", wheels);

//     waitUntilWheelFinished(wheels);

//     Serial.println("Result: backward finished");
//     Serial.println("========================================");

//     delay(1000);
// }

// void testTurnLeft(uint32_t durationMs) {
//     Serial.println();
//     Serial.println("========================================");

//     Serial.print("Command: wheels.turnLeft(");
//     Serial.print(durationMs);
//     Serial.println(")");

//     wheels.turnLeft(durationMs);

//     printWheelState("After command", wheels);

//     waitUntilWheelFinished(wheels);

//     Serial.println("Result: turn left finished");
//     Serial.println("========================================");

//     delay(1000);
// }

// void testTurnRight(uint32_t durationMs) {
//     Serial.println();
//     Serial.println("========================================");

//     Serial.print("Command: wheels.turnRight(");
//     Serial.print(durationMs);
//     Serial.println(")");

//     wheels.turnRight(durationMs);

//     printWheelState("After command", wheels);

//     waitUntilWheelFinished(wheels);

//     Serial.println("Result: turn right finished");
//     Serial.println("========================================");

//     delay(1000);
// }

// // =====================================================
// // Manual stop test
// // =====================================================

// void testManualStop() {
//     Serial.println();
//     Serial.println("========================================");
//     Serial.println("Command: wheels.forward(5000)");
//     Serial.println("Manual stop after 1500 ms");

//     wheels.forward(5000);

//     printWheelState("After forward command", wheels);

//     unsigned long startTime = millis();
//     unsigned long lastPrintTime = 0;

//     while (millis() - startTime < 1500) {
//         wheels.update();

//         if (
//             millis() - lastPrintTime >=
//             STATE_PRINT_INTERVAL_MS
//         ) {
//             lastPrintTime = millis();

//             printWheelState(
//                 "Wheel state",
//                 wheels
//             );
//         }

//         yield();
//     }

//     Serial.println("Command: wheels.stop()");

//     wheels.stop();

//     printWheelState("After stop", wheels);

//     Serial.println("Result: manual stop finished");
//     Serial.println("========================================");

//     delay(1000);
// }

// // =====================================================
// // Setup
// // =====================================================

// void setup() {
//     Serial.begin(115200);

//     delay(1500);

//     Serial.println();
//     Serial.println("========================================");
//     Serial.println("Dual wheel state test");
//     Serial.println("Motor IDs: 000 and 001");
//     Serial.println("========================================");

//     Motion::begin();

//     // =====================================================
//     // Bind motors 000 and 001 as dual wheel controller.
//     // The library sets mode 7 and sends stop/P1500 warm-up.
//     // =====================================================

//     wheels = Motion::WheelController::dual(0, 1);

//     if (!wheels.isBound()) {
//         Serial.println("ERROR: wheel bind failed");

//         while (true) {
//             delay(1000);
//         }
//     }

//     Serial.println("Wheel bound");

//     printWheelState("Initial state", wheels);

//     delay(1000);

//     // =====================================================
//     // Timed movement tests
//     // =====================================================

//     testForward(2000);

//     testBackward(2000);

//     testTurnLeft(1000);

//     testTurnRight(1000);

//     // =====================================================
//     // Manual stop test
//     // =====================================================

//     testManualStop();

//     // =====================================================
//     // Release
//     // =====================================================

//     Serial.println();
//     Serial.println("Releasing wheels");

//     wheels.release();

//     printWheelState("After release", wheels);

//     Serial.print("isBound after release: ");

//     Serial.println(
//         wheels.isBound()
//             ? "true"
//             : "false"
//     );

//     Serial.println();
//     Serial.println("Wheel state test finished");
// }

// void loop() {
//     // All wheel actions are run and updated inside setup().
//     delay(10);
// }

