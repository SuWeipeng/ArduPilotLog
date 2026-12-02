# XKF3 · 可拆实例表（`XKF30`, `XKF31`, ...｜拆分键: `C`）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `XKF3`
- **ArduPilotLog 表名规则**: 开启 `table_split` 时，ArduPilotLog 按第 2 列 `C` 的值拆分为 `XKF30`、`XKF31` 等独立表；关闭 `table_split` 时表名为 `XKF3`。
- **源码说明**: EKF3 innovations
- **所属专题**: [03 · EKF/姿态/导航融合](../topics/03_ekf_nav.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `C` | `B` (uint8_t) | instance | - | EKF3 core this data is for |
| `IVN` | `c` (int16_t * 100) | m/s | DB/CSV 已自动 `/100.0`，勿再除 100 | Innovation in velocity (North component) |
| `IVE` | `c` (int16_t * 100) | m/s | DB/CSV 已自动 `/100.0`，勿再除 100 | Innovation in velocity (East component) |
| `IVD` | `c` (int16_t * 100) | m/s | DB/CSV 已自动 `/100.0`，勿再除 100 | Innovation in velocity (Down component) |
| `IPN` | `c` (int16_t * 100) | m | DB/CSV 已自动 `/100.0`，勿再除 100 | Innovation in position (North component) |
| `IPE` | `c` (int16_t * 100) | m | DB/CSV 已自动 `/100.0`，勿再除 100 | Innovation in position (East component) |
| `IPD` | `c` (int16_t * 100) | m | DB/CSV 已自动 `/100.0`，勿再除 100 | Innovation in position (Down component) |
| `IMX` | `h` (int16_t) | mGauss | - | Innovation in magnetic field strength (X-axis component) |
| `IMY` | `h` (int16_t) | mGauss | - | Innovation in magnetic field strength (Y-axis component) |
| `IMZ` | `h` (int16_t) | mGauss | - | Innovation in magnetic field strength (Z-axis component) |
| `IYAW` | `c` (int16_t * 100) | deg | DB/CSV 已自动 `/100.0`，勿再除 100 | Innovation in vehicle yaw |
| `IVT` | `c` (int16_t * 100) | UNKNOWN | DB/CSV 已自动 `/100.0`，勿再除 100 | Innovation in true-airspeed |
| `RErr` | `f` (float) | - | - | Accumulated relative error of this core with respect to active primary core |
| `ErSc` | `f` (float) | - | - | A consolidated error score where higher numbers are less healthy |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 创新量（Innovation = 观测量 − 预测值）本身带物理单位（速度 `m/s`、位置 `m`、磁场 `mGauss`、航向 `deg`）；要看是否超过门限，请结合 `XKF4` 中的归一化创新比 `SV/SP/SH/SM`。
- `ErSc` 越低越健康，核心切换（`ERR Subsys=24`）时通常是因为主核 `ErSc` 显著高于备核。
<!-- MANUAL-NOTES:END -->
