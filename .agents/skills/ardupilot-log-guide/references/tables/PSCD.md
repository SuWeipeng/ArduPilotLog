# PSCD · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `PSCD`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `PSCD`，不会再按第 2 列拆分。
- **源码说明**: Position Control Down
- **所属专题**: [05 · 姿态/角速度/位置PID控制](../topics/05_attitude_rate_pid.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `DPD` | `f` (float) | m | - | Desired position relative to EKF origin + Offsets |
| `TPD` | `f` (float) | m | - | Target position relative to EKF origin |
| `PD` | `f` (float) | m | - | Position relative to EKF origin |
| `DVD` | `f` (float) | m/s | - | Desired velocity Down |
| `TVD` | `f` (float) | m/s | - | Target velocity Down |
| `VD` | `f` (float) | m/s | - | Velocity Down |
| `DAD` | `f` (float) | m/s/s | - | Desired acceleration Down |
| `TAD` | `f` (float) | m/s/s | - | Target acceleration Down |
| `AD` | `f` (float) | m/s/s | - | Acceleration Down |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 垂向（Down 向下为正）位置-速度-加速度三环目标与实测对比；配合 `PIDA` 和 PyTool `E07_ALT_HOLD_PID.py` 排查定高控制。
<!-- MANUAL-NOTES:END -->
