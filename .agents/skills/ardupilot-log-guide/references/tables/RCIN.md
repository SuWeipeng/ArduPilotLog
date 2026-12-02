# RCIN · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `RCIN`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `RCIN`，不会再按第 2 列拆分。
- **源码说明**: RC input channels to vehicle
- **所属专题**: [06 · 电池/遥控/舵机电机/ESC/CAN](../topics/06_power_rc_esc_can.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `C1` | `H` (uint16_t) | us | - | channel 1 input |
| `C2` | `H` (uint16_t) | us | - | channel 2 input |
| `C3` | `H` (uint16_t) | us | - | channel 3 input |
| `C4` | `H` (uint16_t) | us | - | channel 4 input |
| `C5` | `H` (uint16_t) | us | - | channel 5 input |
| `C6` | `H` (uint16_t) | us | - | channel 6 input |
| `C7` | `H` (uint16_t) | us | - | channel 7 input |
| `C8` | `H` (uint16_t) | us | - | channel 8 input |
| `C9` | `H` (uint16_t) | us | - | channel 9 input |
| `C10` | `H` (uint16_t) | us | - | channel 10 input |
| `C11` | `H` (uint16_t) | us | - | channel 11 input |
| `C12` | `H` (uint16_t) | us | - | channel 12 input |
| `C13` | `H` (uint16_t) | us | - | channel 13 input |
| `C14` | `H` (uint16_t) | us | - | channel 14 input |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 用于核对飞手打杆动作与拨杆状态（默认 Copter：`C1=Roll`, `C2=Pitch`, `C3=Throttle`, `C4=Yaw`）；配合 `RCI2.Flags` 判断是否触发遥控失控保护。
<!-- MANUAL-NOTES:END -->
