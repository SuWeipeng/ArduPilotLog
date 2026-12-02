# XKT · 可拆实例表（`XKT0`, `XKT1`, ...｜拆分键: `C`）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `XKT`
- **ArduPilotLog 表名规则**: 开启 `table_split` 时，ArduPilotLog 按第 2 列 `C` 的值拆分为 `XKT0`、`XKT1` 等独立表；关闭 `table_split` 时表名为 `XKT`。
- **源码说明**: EKF3 timing information
- **所属专题**: [03 · EKF/姿态/导航融合](../topics/03_ekf_nav.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `C` | `B` (uint8_t) | instance | - | EKF core this message instance applies to |
| `Cnt` | `I` (uint32_t) | s | - | count of samples used to create this message |
| `IMUMin` | `f` (float) | s | - | smallest IMU sample interval |
| `IMUMax` | `f` (float) | s | - | largest IMU sample interval |
| `EKFMin` | `f` (float) | s | - | low-passed achieved average time step rate for the EKF (minimum) |
| `EKFMax` | `f` (float) | s | - | low-passed achieved average time step rate for the EKF (maximum) |
| `AngMin` | `f` (float) | s | - | accumulated measurement time interval for the delta angle (minimum) |
| `AngMax` | `f` (float) | s | - | accumulated measurement time interval for the delta angle (maximum) |
| `VMin` | `f` (float) | s | - | accumulated measurement time interval for the delta velocity (minimum) |
| `VMax` | `f` (float) | s | - | accumulated measurement time interval for the delta velocity (maximum) |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 每核 5 s 一条：用于确认主循环卡顿（`PM.MaxT` 尖峰）是否导致 IMU/EKF 积分步长异常拉长（`IMUMax`、`EKFMax`、`AngMax`、`VMax` 同步暴涨，单位为秒 `s`）。详见 PyTool `doc/05_log_health.md` §1.2。
<!-- MANUAL-NOTES:END -->
