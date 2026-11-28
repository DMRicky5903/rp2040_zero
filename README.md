# rp2040_zero

基于 **Waveshare RP2040 Zero** 的桌面机器人 / 智能伙伴固件：采集环境传感器数据、在 OLED 上显示表情与信息，并通过 USB 串口的 JSON 指令控制车轮与云台电机。

## 主要功能

- **三种模式**，长按压力传感器 1 秒循环切换：
  - `Standby (0)`：OLED 显示 RTC 时间、日期、星期、温湿度、气压和照度；可接收串口文字消息并显示。
  - `Interactive (1)`：大眼睛动画（11 种表情、随机自动切换、自动眨眼）与 10 种特效轮播。
  - `Explore (2)`：驱动双轮底盘和两个云台舵机，并定时上报电机与传感器状态。
- 传感器：BME280（温湿度/气压）、BH1750（照度）、MPU6050（六轴 IMU）、HC-SR04（超声波测距）、KY-037（声音/拍手检测）、压力传感器。
- USB 串口 **115200 baud**，JSON 命令下行、状态上行（每 500 ms）。
- RP2040 硬件 RTC，可通过串口指令校准时间。

## 硬件接线

| 模块 / 信号 | 接口 | RP2040 Zero 引脚 |
| --- | --- | --- |
| OLED SSD1309 128×64 | I²C @ `0x3C` | SDA = GP4, SCL = GP5 |
| BME280 | I²C @ `0x76`（失败时尝试 `0x77`） | 与上方共用 I²C |
| BH1750 | I²C | 与上方共用 I²C |
| MPU6050 | I²C @ `0x68` | 与上方共用 I²C |
| 串口总线舵机（车轮 + 云台） | Software UART @ 115200 | TX = GP13, RX = GP14 |
| HC-SR04  Trig / Echo | GPIO | GP10 / GP11 |
| KY-037 声音模拟 | ADC12 | A0 (GP26) |
| 压力传感器模拟 | ADC12 | A1 (GP27) |

电机 ID 分配（不可重复）：车轮 `0`、`1`；云台 `10`、`11`。舵机协议为 `#xxxPMODn!`、`#xxxPppppTtttt!`、`#xxxPRAD!` 形式；云台使用位置模式（mode 1，T3000），车轮使用连续转动模式（mode 7）。云台安全范围 `500–2500`，中心 `1500`；双云台镜像关系为 `第二电机位置 = 3000 - 第一电机位置`。

## 编译与烧录

使用 VS Code + PlatformIO：

```bash
pio run                  # 编译
pio run -t upload        # 烧录（按住 BOOTSEL 进入下载模式）
pio device monitor       # 串口监视器，115200
```

环境 `rp2040-zero`：`board = waveshare_rp2040_zero`，`framework = arduino`；platform 使用 `maxgerhardt/platform-raspberrypi` 的 GitHub 地址。依赖库见 `platformio.ini`（Adafruit BME280 / Unified Sensor / MPU6050 / GFX / BusIO、BH1750、ArduinoJson、DIYables_OLED_SSD1309、U8g2、efont 等）。

## 串口 JSON 协议

每条指令为一行 JSON（LF 或 CRLF 结尾），非法 JSON 会被忽略。

### 下行指令（PC → 板子）

| 指令 | 适用模式 | 参数 | 说明 |
| --- | --- | --- | --- |
| `Time.begin` | 任意 | `year`, `month`, `day`, `weekday`（0=周日）, `hour`, `minute`, `second` | 校准 RTC，可重复执行 |
| `OledDisplay.showMessage` | 仅 0 | `message` | OLED 显示文字，默认 5 秒 |
| `wheels.forward` / `wheels.backward` / `wheels.turnLeft` / `wheels.turnRight` | 仅 2 | `durationMs` | 定时运动，由软件计时自动停止 |
| `wheels.stop` | 仅 2 | 无 | 立即停车 |
| `gimbal1.moveTo` / `gimbal2.moveTo` | 仅 2 | `position`（500–2500） | 云台转到绝对位置 |

示例：

```json
{"cmd":"Time.begin","year":2026,"month":11,"day":28,"weekday":6,"hour":18,"minute":30,"second":0}
{"cmd":"OledDisplay.showMessage","message":"準備瞓覺啦"}
{"cmd":"wheels.forward","durationMs":2000}
{"cmd":"gimbal1.moveTo","position":1800}
```

### 上行状态（板子 → PC，每 500 ms）

- 模式切换时：`{"state":{"mode":"Standby"}}`（`Standby` / `Interactive` / `Explore`）
- 模式 2：`{"state":{"motor":{"wheel":{...},"wheels":{...},"gimbal":{...}}}}`，含 `action`、`active`、`durationMs`、`remainingMs` / `targetPosition`、`currentPosition`
- 模式 0、2：`{"state":{"sensorData":{...}}}`，含温度、湿度、气压、照度、三轴加速度/角速度、姿态角、移动/转动标志、障碍距离、声音与拍手、压力模拟值与按压标志

传感器读数失败时为 `NaN`，对应 I²C 初始化失败信息会打印到串口监视器。

## 目录结构

```
src/main.cpp                 主程序：模式调度、命令解析、状态上报
lib/GY45S/                   串口舵机驱动（车轮/云台控制器）
lib/Sensor/                  传感器读取、滤波与事件检测
lib/OLED/                    OLED 显示、表情、特效与字体
lib/Mode/                    模式状态机（长按切换）
lib/MSG/                     JSON 串口通信
lib/Time/                    RP2040 RTC 封装
include/  lib/  test/        PlatformIO 标准目录（其中的 README 为工具生成模板）
```

## 注意事项

- 开机 RTC 默认设为 `2026-01-01 01:01:01`，断电后时间不保持；需要每次上电用 `Time.begin` 校准。
- 车轮的定时动作依赖 `wheels.update()`，仅在 `Explore` 模式中调用；切出该模式时会自动停车、云台回中（`1500`）。
- 云台 `currentPosition` 只有在成功读取 `PRAD` 反馈后才更新；`state()` 中 `active` 表示当前位置与目标的偏差大于 30。
- `Interactive` 模式下的特效与循环文字是测试效果；特效每 4 秒切换一个、显示 3 秒，文字每 10 秒显示 5 秒。
- 舵机 ID 可用 `Motion::assignMotorID()` 分配（广播 ID 255，一次只接一个舵机）；重复 ID 会导致控制器绑定失败。
