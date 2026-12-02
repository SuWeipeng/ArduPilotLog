# RCOU · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `RCOU`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `RCOU`，不会再按第 2 列拆分。
- **源码说明**: Servo channel output values 1 to 14
- **所属专题**: [06 · 电池/遥控/舵机电机/ESC/CAN](../topics/06_power_rc_esc_can.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `C1` | `H` (uint16_t) | us | - | channel 1 output |
| `C2` | `H` (uint16_t) | us | - | channel 2 output |
| `C3` | `H` (uint16_t) | us | - | channel 3 output |
| `C4` | `H` (uint16_t) | us | - | channel 4 output |
| `C5` | `H` (uint16_t) | us | - | channel 5 output |
| `C6` | `H` (uint16_t) | us | - | channel 6 output |
| `C7` | `H` (uint16_t) | us | - | channel 7 output |
| `C8` | `H` (uint16_t) | us | - | channel 8 output |
| `C9` | `H` (uint16_t) | us | - | channel 9 output |
| `C10` | `H` (uint16_t) | us | - | channel 10 output |
| `C11` | `H` (uint16_t) | us | - | channel 11 output |
| `C12` | `H` (uint16_t) | us | - | channel 12 output |
| `C13` | `H` (uint16_t) | us | - | channel 13 output |
| `C14` | `H` (uint16_t) | us | - | channel 14 output |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 飞控实际输出给 1~14 通道执行器的 PWM 脉宽（15~18 通道在 `RCO2`，19~32 通道在 `RCO3`）。检查悬停时对角电机/舵机是否长期偏置（提示重心偏、推力线歪、或结构变形）以及是否触及输出上下限（饱和）。
<!-- MANUAL-NOTES:END -->
