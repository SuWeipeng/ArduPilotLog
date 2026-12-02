# POWR · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `POWR`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `POWR`，不会再按第 2 列拆分。
- **源码说明**: System power information
- **所属专题**: [01 · 事件/错误/模式/系统健康](../topics/01_events_err_mode.md), [06 · 电池/遥控/舵机电机/ESC/CAN](../topics/06_power_rc_esc_can.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `Vcc` | `f` (float) | V | - | Flight board voltage |
| `VServo` | `f` (float) | V | - | Servo rail voltage |
| `Flags` | `H` (uint16_t) | - | - | System power flags `[Bitmask: AP_HAL::AnalogIn::PowerStatusFlag]` |
| `AccFlags` | `H` (uint16_t) | - | - | Accumulated System power flags; all flags which have ever been set `[Bitmask: AP_HAL::AnalogIn::PowerStatusFlag]` |
| `Safety` | `B` (uint8_t) | - | - | Hardware Safety Switch status |

## 枚举与位掩码定义

### `Flags` (Bitmask: `AP_HAL::AnalogIn::PowerStatusFlag`)

| 值 | 名称 | 说明 |
| :--- | :--- | :--- |
| `1` | `BRICK_VALID` | main brick power supply valid |
| `2` | `SERVO_VALID` | main servo power supply valid for FMU |
| `4` | `USB_CONNECTED` | USB power is connected |
| `8` | `PERIPH_OVERCURRENT` | peripheral supply is in over-current state |
| `16` | `PERIPH_HIPOWER_OVERCURRENT` | hi-power peripheral supply is in over-current state |
| `32` | `CHANGED` | Power status has changed since boot |

### `AccFlags` (Bitmask: `AP_HAL::AnalogIn::PowerStatusFlag`)

| 值 | 名称 | 说明 |
| :--- | :--- | :--- |
| `1` | `BRICK_VALID` | main brick power supply valid |
| `2` | `SERVO_VALID` | main servo power supply valid for FMU |
| `4` | `USB_CONNECTED` | USB power is connected |
| `8` | `PERIPH_OVERCURRENT` | peripheral supply is in over-current state |
| `16` | `PERIPH_HIPOWER_OVERCURRENT` | hi-power peripheral supply is in over-current state |
| `32` | `CHANGED` | Power status has changed since boot |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 正常飞控供电 `Vcc` 约 `4.8V ~ 5.2V`；若跌到 `< 4.6V` 或剧烈抖动，警惕 BEC/供电瞬断。
- `AccFlags` 是“上电以来累计触发过的标志位”，若出现 `8(PERIPH_OVERCURRENT)` 或 `16(PERIPH_HIPOWER_OVERCURRENT)` 说明外设供电发生过过流。
<!-- MANUAL-NOTES:END -->
