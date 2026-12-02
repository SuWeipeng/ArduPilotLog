# PSCE · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `PSCE`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `PSCE`，不会再按第 2 列拆分。
- **源码说明**: Position Control East
- **所属专题**: [05 · 姿态/角速度/位置PID控制](../topics/05_attitude_rate_pid.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `DPE` | `f` (float) | m | - | Desired position relative to EKF origin + Offsets |
| `TPE` | `f` (float) | m | - | Target position relative to EKF origin |
| `PE` | `f` (float) | m | - | Position relative to EKF origin |
| `DVE` | `f` (float) | m/s | - | Desired velocity East |
| `TVE` | `f` (float) | m/s | - | Target velocity East |
| `VE` | `f` (float) | m/s | - | Velocity East |
| `DAE` | `f` (float) | m/s/s | - | Desired acceleration East |
| `TAE` | `f` (float) | m/s/s | - | Target acceleration East |
| `AE` | `f` (float) | m/s/s | - | Acceleration East |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 东向位置-速度-加速度三环对照表，含义同 [PSCN.md](./PSCN.md)。
<!-- MANUAL-NOTES:END -->
