#pragma once

#include <Arduino.h>

namespace Motion {
namespace Config {

// =====================================================
// Basic motor
// =====================================================

constexpr uint8_t DEFAULT_MOTOR_MODE = 7;
constexpr int MOTOR_STOP_SPEED = 1500;

// =====================================================
// Single motor
// =====================================================

constexpr int SINGLE_CLOCKWISE_SPEED = 2000;
constexpr int SINGLE_COUNTER_CLOCKWISE_SPEED = 2000;

// =====================================================
// Wheels
// =====================================================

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

constexpr int GIMBAL_FORWARD_MOTOR1_SPEED = 2200;
constexpr int GIMBAL_FORWARD_MOTOR2_SPEED = 800;

constexpr int GIMBAL_BACKWARD_MOTOR1_SPEED = 800;
constexpr int GIMBAL_BACKWARD_MOTOR2_SPEED = 2200;

constexpr uint32_t GIMBAL_MAX_FORWARD_MS = 3000;
constexpr uint32_t GIMBAL_MAX_BACKWARD_MS = 3000;



}
}

// #include <Arduino.h>
// #include <SerialPIO.h>

// #include <MotionMotor.h>

// // =====================================================
// // Pin and serial configuration
// // =====================================================

// constexpr uint8_t MOTOR_TX_PIN = 13;
// constexpr uint8_t MOTOR_RX_PIN = 14;
// constexpr uint32_t MOTOR_BAUD = 115200;

// // =====================================================
// // Motor objects
// // =====================================================

// SerialPIO motorSerial(
//     MOTOR_TX_PIN,
//     MOTOR_RX_PIN
// );

// Motion::Motor leftMotor(
//     motorSerial,
//     0
// );

// Motion::Motor rightMotor(
//     motorSerial,
//     1
// );

// // =====================================================
// // Test configuration
// // =====================================================

// constexpr uint32_t ACTION_DURATION_MS = 1000;
// constexpr uint32_t WAIT_DURATION_MS = 500;

// // =====================================================
// // Test states
// // =====================================================

// enum class TestStep : uint8_t {
//     Forward,
//     Backward,
//     TurnLeft,
//     TurnRight,
//     Finished
// };

// TestStep currentStep = TestStep::Forward;

// unsigned long stepStartTime = 0;
// bool stepStarted = false;

// // =====================================================
// // Test helpers
// // =====================================================

// const char* getStepName(TestStep step) {
//     switch (step) {
//         case TestStep::Forward:
//             return "FORWARD";

//         case TestStep::Backward:
//             return "BACKWARD";

//         case TestStep::TurnLeft:
//             return "TURN LEFT";

//         case TestStep::TurnRight:
//             return "TURN RIGHT";

//         case TestStep::Finished:
//             return "FINISHED";

//         default:
//             return "UNKNOWN";
//     }
// }

// void stopWheels() {
//     Motion::Wheels::stop();

//     Serial.println("[TEST] Wheels stopped");
// }

// void startCurrentStep() {
//     Serial.print("[TEST] Start: ");
//     Serial.println(getStepName(currentStep));

//     switch (currentStep) {
//         case TestStep::Forward:
//             Motion::Wheels::forward(
//                 ACTION_DURATION_MS
//             );
//             break;

//         case TestStep::Backward:
//             Motion::Wheels::backward(
//                 ACTION_DURATION_MS
//             );
//             break;

//         case TestStep::TurnLeft:
//             Motion::Wheels::turnLeft(
//                 ACTION_DURATION_MS
//             );
//             break;

//         case TestStep::TurnRight:
//             Motion::Wheels::turnRight(
//                 ACTION_DURATION_MS
//             );
//             break;

//         case TestStep::Finished:
//             stopWheels();
//             Serial.println("[TEST] Test finished");
//             break;
//     }

//     stepStartTime = millis();
//     stepStarted = true;
// }

// void moveToNextStep() {
//     switch (currentStep) {
//         case TestStep::Forward:
//             currentStep = TestStep::Backward;
//             break;

//         case TestStep::Backward:
//             currentStep = TestStep::TurnLeft;
//             break;

//         case TestStep::TurnLeft:
//             currentStep = TestStep::TurnRight;
//             break;

//         case TestStep::TurnRight:
//             currentStep = TestStep::Finished;
//             break;

//         case TestStep::Finished:
//             break;
//     }

//     stepStarted = false;

//     Serial.print("[TEST] Next: ");
//     Serial.println(getStepName(currentStep));
// }

// // =====================================================
// // Arduino setup
// // =====================================================

// void setup() {
//     Serial.begin(115200);
//     delay(1500);

//     Serial.println();
//     Serial.println("==============================");
//     Serial.println("MotionMotor wheels test");
//     Serial.println("==============================");

//     motorSerial.begin(MOTOR_BAUD);
//     delay(500);

//     Serial.println("[TEST] Motor serial started");

//     // 设置两个 GY45S 马达的模式
//     leftMotor.begin(7);
//     delay(200);

//     rightMotor.begin(7);
//     delay(500);

//     Serial.println("[TEST] Motor modes configured");

//     // 设置左右轮
//     Motion::Wheels::begin(
//         leftMotor,
//         rightMotor
//     );

//     // 先停止，确认初始状态安全
//     Motion::Wheels::stop();

//     delay(500);

//     Serial.println("[TEST] Wheels initialized");
//     Serial.println();

//     startCurrentStep();
// }

// // =====================================================
// // Arduino loop
// // =====================================================

// void loop() {
//     // 必须持续更新车轮控制器
//     Motion::Wheels::update();

//     if (currentStep == TestStep::Finished) {
//         return;
//     }

//     unsigned long now = millis();

//     if (!stepStarted) {
//         startCurrentStep();
//         return;
//     }

//     // 当前动作结束后，再等待一小段时间
//     if (now - stepStartTime >=
//         ACTION_DURATION_MS + WAIT_DURATION_MS) {

//         stopWheels();
//         moveToNextStep();
//     }
// }
//==========================================================================================================
//#include <Arduino.h>
// #include <SerialPIO.h>

// #include <MotionMotor.h>

// // =====================================================
// // Motor connection
// // =====================================================

// constexpr uint8_t MOTOR_TX_PIN = 13;
// constexpr uint8_t MOTOR_RX_PIN = 14;
// constexpr uint32_t MOTOR_BAUD = 115200;

// // =====================================================
// // Motor ID 000
// // =====================================================


// SerialPIO motorSerial(
//     MOTOR_TX_PIN,
//     MOTOR_RX_PIN
// );

// Motion::Motor motor000(
//     motorSerial,
//     0
// );



// // =====================================================
// // Test configuration
// // =====================================================

// constexpr uint32_t ROTATE_DURATION_MS = 5000;

// bool testFinished = false;

// // =====================================================
// // Setup
// // =====================================================

// void setup() {
//     Serial.begin(115200);
//     delay(1500);

//     Serial.println();
//     Serial.println("==============================");
//     Serial.println("Single motor test");
//     Serial.println("Motor ID: 000");
//     Serial.println("Direction: clockwise");
//     Serial.println("Duration: 5 seconds");
//     Serial.println("==============================");

//     // 啟動馬達 UART
//     motorSerial.begin(MOTOR_BAUD);
//     delay(500);

//     // 設定 ID 000 的馬達模式
//     motor000.begin(7);
//     delay(500);

//     // 建立單獨馬達控制器
//     Motion::SingleMotor::begin(
//         motor000
//     );

//     delay(500);

//     Serial.println("[TEST] Motor 000 clockwise started");

//     // 順時針旋轉 5 秒
//     Motion::SingleMotor::clockwise(
//         ROTATE_DURATION_MS
//     );
// }

// // =====================================================
// // Loop
// // =====================================================

// void loop() {
//     // 必須持續呼叫 update()
//     Motion::SingleMotor::update();

//     if (!testFinished &&
//         !Motion::SingleMotor::isRunning()) {

//         testFinished = true;

//         Serial.println("[TEST] Motor 000 stopped");
//         Serial.println("[TEST] Test finished");
//     }
// }
//==========================================================================================================
//#include <Arduino.h>
// #include <SerialPIO.h>

// #include <MotionMotor.h>

// // =====================================================
// // Configuration
// // =====================================================

// constexpr uint8_t MOTOR_TX_PIN = 13;
// constexpr uint8_t MOTOR_RX_PIN = 14;
// constexpr uint32_t MOTOR_BAUD = 115200;

// constexpr uint8_t GIMBAL_MOTOR_1_ID = 0;
// constexpr uint8_t GIMBAL_MOTOR_2_ID = 1;

// constexpr uint32_t GIMBAL_ACTION_DURATION_MS = 5000;
// constexpr uint32_t WAIT_DURATION_MS = 1000;

// // =====================================================
// // Motor objects
// // =====================================================

// SerialPIO motorSerial(
//     MOTOR_TX_PIN,
//     MOTOR_RX_PIN
// );

// Motion::Motor gimbalMotor1(
//     motorSerial,
//     GIMBAL_MOTOR_1_ID
// );

// Motion::Motor gimbalMotor2(
//     motorSerial,
//     GIMBAL_MOTOR_2_ID
// );

// // =====================================================
// // Test states
// // =====================================================

// enum class TestStep : uint8_t {
//     Forward,
//     WaitAfterForward,
//     Backward,
//     Finished
// };

// TestStep currentStep = TestStep::Forward;

// unsigned long stepStartTime = 0;
// bool stepStarted = false;

// // =====================================================
// // Helper functions
// // =====================================================

// const char* stepName(TestStep step) {
//     switch (step) {
//         case TestStep::Forward:
//             return "GIMBAL FORWARD";

//         case TestStep::WaitAfterForward:
//             return "WAIT AFTER FORWARD";

//         case TestStep::Backward:
//             return "GIMBAL BACKWARD";

//         case TestStep::Finished:
//             return "FINISHED";

//         default:
//             return "UNKNOWN";
//     }
// }

// void stopGimbal() {
//     Motion::Gimbal::stop();

//     Serial.println(
//         "[TEST] Gimbal stopped"
//     );
// }

// void startCurrentStep() {
//     Serial.print("[TEST] Start: ");
//     Serial.println(stepName(currentStep));

//     switch (currentStep) {
//         case TestStep::Forward:
//             Motion::Gimbal::forward(
//                 GIMBAL_ACTION_DURATION_MS
//             );
//             break;

//         case TestStep::WaitAfterForward:
//             stopGimbal();
//             break;

//         case TestStep::Backward:
//             Motion::Gimbal::backward(
//                 GIMBAL_ACTION_DURATION_MS
//             );
//             break;

//         case TestStep::Finished:
//             stopGimbal();

//             Serial.print(
//                 "[TEST] Final gimbal position: "
//             );

//             Serial.println(
//                 Motion::Gimbal::position()
//             );

//             Serial.println(
//                 "[TEST] Test finished"
//             );
//             break;
//     }

//     stepStartTime = millis();
//     stepStarted = true;
// }

// void moveToNextStep() {
//     switch (currentStep) {
//         case TestStep::Forward:
//             currentStep = TestStep::WaitAfterForward;
//             break;

//         case TestStep::WaitAfterForward:
//             currentStep = TestStep::Backward;
//             break;

//         case TestStep::Backward:
//             currentStep = TestStep::Finished;
//             break;

//         case TestStep::Finished:
//             break;
//     }

//     stepStarted = false;

//     Serial.print("[TEST] Next: ");
//     Serial.println(stepName(currentStep));
// }

// // =====================================================
// // Setup
// // =====================================================

// void setup() {
//     Serial.begin(115200);
//     delay(1500);

//     Serial.println();
//     Serial.println("==============================");
//     Serial.println("MotionMotor gimbal test");
//     Serial.println("==============================");

//     motorSerial.begin(MOTOR_BAUD);
//     delay(500);

//     Serial.println(
//         "[TEST] Motor serial started"
//     );

//     // 設定兩個 GY45S 馬達模式
//     gimbalMotor1.begin(7);
//     delay(200);

//     gimbalMotor2.begin(7);
//     delay(500);

//     Serial.println(
//         "[TEST] Motor modes configured"
//     );

//     // 將 ID 000 和 ID 001 組成雲台
//     Motion::Gimbal::begin(
//         gimbalMotor1,
//         gimbalMotor2
//     );

//     // 測試開始前先停止
//     Motion::Gimbal::stop();

//     delay(500);

//     Serial.println(
//         "[TEST] Gimbal initialized"
//     );

//     Serial.print(
//         "[TEST] Initial position: "
//     );

//     Serial.println(
//         Motion::Gimbal::position()
//     );

//     Serial.println();

//     startCurrentStep();
// }

// // =====================================================
// // Loop
// // =====================================================

// void loop() {
//     // 必須持續更新雲台控制器
//     Motion::Gimbal::update();

//     if (currentStep == TestStep::Finished) {
//         return;
//     }

//     unsigned long now = millis();

//     if (!stepStarted) {
//         startCurrentStep();
//         return;
//     }

//     uint32_t currentDuration;

//     if (currentStep == TestStep::WaitAfterForward) {
//         currentDuration = WAIT_DURATION_MS;
//     } else {
//         currentDuration = GIMBAL_ACTION_DURATION_MS;
//     }

//     if (now - stepStartTime >= currentDuration) {
//         stopGimbal();
//         moveToNextStep();
//     }
// }