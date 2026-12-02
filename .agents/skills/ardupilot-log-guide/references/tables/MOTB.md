# MOTB · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `MOTB`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `MOTB`，不会再按第 2 列拆分。
- **源码说明**: Motor mixer information
- **所属专题**: [05 · 姿态/角速度/位置PID控制](../topics/05_attitude_rate_pid.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `LiftMax` | `f` (float) | - | - | Maximum motor compensation gain |
| `BatVolt` | `f` (float) | - | - | Ratio between detected battery voltage and maximum battery voltage |
| `ThLimit` | `f` (float) | - | - | Throttle limit set due to battery current limitations |
| `ThrAvMx` | `f` (float) | - | - | Maximum average throttle that can be used to maintain attitude control, derived from throttle mix params |
| `ThrOut` | `f` (float) | - | - | Throttle output |
| `FailFlags` | `B` (uint8_t) | - | - | bit 0 motor failed, bit 1 motors balanced, should be 2 in normal flight |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- `FailFlags` 正常飞行应恒为 `2`（bit1=1 电机平衡，bit0=0 未失效）；若出现 `bit0=1` 或 `ThrOut >= ThrAvMx`，说明触发了电机饱和/推力受限或单轴失衡（会牺牲油门或姿态优先权）。
<!-- MANUAL-NOTES:END -->
