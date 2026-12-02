# RCI2 · 固定表名（不拆分（末尾数字是表名本身，不是实例号））

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `RCI2`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `RCI2`，不会再按第 2 列拆分。
- **源码说明**: (More) RC input channels to vehicle
- **所属专题**: [06 · 电池/遥控/舵机电机/ESC/CAN](../topics/06_power_rc_esc_can.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `C15` | `H` (uint16_t) | us | - | channel 15 input |
| `C16` | `H` (uint16_t) | us | - | channel 16 input |
| `OMask` | `H` (uint16_t) | - | - | bitmask of RC channels being overridden by mavlink input |
| `Flags` | `B` (uint8_t) | - | - | bitmask of RC state flags `[Bitmask: AP_Logger::RCLoggingFlags]` |

## 枚举与位掩码定义

### `Flags` (Bitmask: `AP_Logger::RCLoggingFlags`)

| 值 | 名称 | 说明 |
| :--- | :--- | :--- |
| `1` | `HAS_VALID_INPUT` | true if the system is receiving good RC values |
| `2` | `IN_RC_FAILSAFE` | true if the system is current in RC failsafe |
| `4` | `RC_PROTOCOL_FAILSAFE` | true if the RC Protocol library is indicating the RC receiver is indicating failsafe via its protocol |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 注意 `RCI2` 末尾的 `2` 是消息名本身（`15~16` 通道扩展），**不是实例号**，不拆表。
- `Flags` 正常飞行应为 `1 (HAS_VALID_INPUT)`；出现 `2` 或 `4` 说明遥控链路进入 Failsafe，`OMask != 0` 说明地面站/伴随计算机正在通过 `RC_CHANNELS_OVERRIDE` 接管通道。
<!-- MANUAL-NOTES:END -->
