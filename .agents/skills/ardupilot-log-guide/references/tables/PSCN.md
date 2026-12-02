# PSCN · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `PSCN`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `PSCN`，不会再按第 2 列拆分。
- **源码说明**: Position Control North
- **所属专题**: [05 · 姿态/角速度/位置PID控制](../topics/05_attitude_rate_pid.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `DPN` | `f` (float) | m | - | Desired position relative to EKF origin |
| `TPN` | `f` (float) | m | - | Target position relative to EKF origin |
| `PN` | `f` (float) | m | - | Position relative to EKF origin |
| `DVN` | `f` (float) | m/s | - | Desired velocity North |
| `TVN` | `f` (float) | m/s | - | Target velocity North |
| `VN` | `f` (float) | m/s | - | Velocity North |
| `DAN` | `f` (float) | m/s/s | - | Desired acceleration North |
| `TAN` | `f` (float) | m/s/s | - | Target acceleration North |
| `AN` | `f` (float) | m/s/s | - | Acceleration North |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 北向位置-速度-加速度三环目标与实测对比：`D*`（Desired 上层规划）、`T*`（Target 限幅/整形后目标）、无前缀（EKF 实测）。配合 `PSCE` 及 PyTool `E10_LOITER_PID.py`、`A06_MPC_NE_REVIEW.py`。
<!-- MANUAL-NOTES:END -->
