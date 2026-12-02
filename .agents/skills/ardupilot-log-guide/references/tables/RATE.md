# RATE · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `RATE`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `RATE`，不会再按第 2 列拆分。
- **源码说明**: Desired and achieved vehicle attitude rates. Not logged in Fixed Wing Plane modes.
- **所属专题**: [05 · 姿态/角速度/位置PID控制](../topics/05_attitude_rate_pid.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `RDes` | `f` (float) | deg/s | - | vehicle desired roll rate |
| `R` | `f` (float) | deg/s | - | achieved vehicle roll rate |
| `ROut` | `f` (float) | - | - | normalized output for Roll |
| `PDes` | `f` (float) | deg/s | - | vehicle desired pitch rate |
| `P` | `f` (float) | deg/s | - | vehicle pitch rate |
| `POut` | `f` (float) | - | - | normalized output for Pitch |
| `YDes` | `f` (float) | deg/s | - | vehicle desired yaw rate |
| `Y` | `f` (float) | deg/s | - | achieved vehicle yaw rate |
| `YOut` | `f` (float) | - | - | normalized output for Yaw |
| `ADes` | `f` (float) | cm/s/s | - | desired vehicle vertical acceleration |
| `A` | `f` (float) | cm/s/s | - | achieved vehicle vertical acceleration |
| `AOut` | `f` (float) | - | - | percentage of vertical thrust output current being used |
| `AOutSlew` | `f` (float) | - | - | vertical thrust output slew rate |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 角速度环核心表：先看 `RDes/R`、`PDes/P`、`YDes/Y` 跟踪延迟与超调，再看 `ROut/POut/YOut` 是否长期偏置或打满（通常范围 `-1 ~ +1`）；油门环看 `ADes/A` 与 `AOut`。
<!-- MANUAL-NOTES:END -->
