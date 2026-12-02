# ATT · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `ATT`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `ATT`，不会再按第 2 列拆分。
- **源码说明**: Canonical vehicle attitude
- **所属专题**: [03 · EKF/姿态/导航融合](../topics/03_ekf_nav.md), [05 · 姿态/角速度/位置PID控制](../topics/05_attitude_rate_pid.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `DesRoll` | `f` (float) | deg | - | vehicle desired roll |
| `Roll` | `f` (float) | deg | - | achieved vehicle roll |
| `DesPitch` | `f` (float) | deg | - | vehicle desired pitch |
| `Pitch` | `f` (float) | deg | - | achieved vehicle pitch |
| `DesYaw` | `f` (float) | degheading | - | vehicle desired yaw |
| `Yaw` | `f` (float) | degheading | - | achieved vehicle yaw |
| `AEKF` | `B` (uint8_t) | - | - | active EKF type |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 最常用的姿态跟踪检查表：对比 `DesRoll` vs `Roll`、`DesPitch` vs `Pitch`、`DesYaw` vs `Yaw`；若实测完全跟不上期望，继续查 `RATE`、`PIDR/PIDP/PIDY` 与 `RCOU`。
- `AEKF` 表示当前生效的姿态源（常见 `3=EKF3`，`0=DCM`）。
<!-- MANUAL-NOTES:END -->
