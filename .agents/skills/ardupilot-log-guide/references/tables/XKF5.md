# XKF5 · 可拆实例表（`XKF50`, `XKF51`, ...｜拆分键: `C`）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `XKF5`
- **ArduPilotLog 表名规则**: 开启 `table_split` 时，ArduPilotLog 按第 2 列 `C` 的值拆分为 `XKF50`、`XKF51` 等独立表；关闭 `table_split` 时表名为 `XKF5`。
- **源码说明**: EKF3 Sensor innovations (primary core) and general dumping ground
- **所属专题**: [03 · EKF/姿态/导航融合](../topics/03_ekf_nav.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `C` | `B` (uint8_t) | instance | - | EKF3 core this data is for |
| `NI` | `B` (uint8_t) | - | - | Normalised flow variance |
| `FIX` | `h` (int16_t) | - | - | Optical flow LOS rate vector innovations from the main nav filter (X-axis) |
| `FIY` | `h` (int16_t) | - | - | Optical flow LOS rate vector innovations from the main nav filter (Y-axis) |
| `AFI` | `h` (int16_t) | - | - | Optical flow LOS rate innovation from terrain offset estimator |
| `HAGL` | `c` (int16_t * 100) | m | DB/CSV 已自动 `/100.0`，勿再除 100 | Height above ground level |
| `TOfs` | `c` (int16_t * 100) | UNKNOWN | DB/CSV 已自动 `/100.0`，勿再除 100 | Estimated vertical position of the terrain relative to the nav filter zero datum |
| `RI` | `c` (int16_t * 100) | UNKNOWN | DB/CSV 已自动 `/100.0`，勿再除 100 | Range finder innovations |
| `rng` | `C` (uint16_t * 100) | UNKNOWN | DB/CSV 已自动 `/100.0`，勿再除 100 | Measured range |
| `Herr` | `C` (uint16_t * 100) | m | DB/CSV 已自动 `/100.0`，勿再除 100 | Filter ground offset state error |
| `eAng` | `f` (float) | rad | - | Magnitude of angular error |
| `eVel` | `f` (float) | m/s | - | Magnitude of velocity error |
| `ePos` | `f` (float) | m | - | Magnitude of position error |
| `BOf` | `f` (float) | m | - | Barometer offset subtracted from raw baro measurement when fusing baro height |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 排查**光流 + 激光定高（RFND/OF）**、以及起飞地面效应气压偏移（`BOf`）时必看此表；`HAGL` 为 EKF 估计的离地高度，`RI` 为测距仪创新量。
<!-- MANUAL-NOTES:END -->
