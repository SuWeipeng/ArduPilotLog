# XKF2 · 可拆实例表（`XKF20`, `XKF21`, ...｜拆分键: `C`）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `XKF2`
- **ArduPilotLog 表名规则**: 开启 `table_split` 时，ArduPilotLog 按第 2 列 `C` 的值拆分为 `XKF20`、`XKF21` 等独立表；关闭 `table_split` 时表名为 `XKF2`。
- **源码说明**: EKF3 estimator secondary outputs
- **所属专题**: [03 · EKF/姿态/导航融合](../topics/03_ekf_nav.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `C` | `B` (uint8_t) | instance | - | EKF3 core this data is for |
| `AX` | `c` (int16_t * 100) | - | DB/CSV 已自动 `/100.0`，勿再除 100 | Estimated accelerometer X bias |
| `AY` | `c` (int16_t * 100) | - | DB/CSV 已自动 `/100.0`，勿再除 100 | Estimated accelerometer Y bias |
| `AZ` | `c` (int16_t * 100) | - | DB/CSV 已自动 `/100.0`，勿再除 100 | Estimated accelerometer Z bias |
| `VWN` | `c` (int16_t * 100) | m/s | DB/CSV 已自动 `/100.0`，勿再除 100 | Estimated wind velocity (moving-to-North component) |
| `VWE` | `c` (int16_t * 100) | m/s | DB/CSV 已自动 `/100.0`，勿再除 100 | Estimated wind velocity (moving-to-East component) |
| `MN` | `h` (int16_t) | mGauss | - | Magnetic field strength (North component) |
| `ME` | `h` (int16_t) | mGauss | - | Magnetic field strength (East component) |
| `MD` | `h` (int16_t) | mGauss | - | Magnetic field strength (Down component) |
| `MX` | `h` (int16_t) | mGauss | - | Magnetic field strength (body X-axis) |
| `MY` | `h` (int16_t) | mGauss | - | Magnetic field strength (body Y-axis) |
| `MZ` | `h` (int16_t) | mGauss | - | Magnetic field strength (body Z-axis) |
| `IDX` | `f` (float) | m/s/s | - | Innovation in vehicle drag acceleration (X-axis component) |
| `IDY` | `f` (float) | m/s/s | - | Innovation in vehicle drag acceleration (Y-axis component) |
| `IS` | `f` (float) | rad | - | Innovation in vehicle sideslip |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- `AX/AY/AZ` 为 EKF 估计的加速度计零偏（若在振动大或猛烈机动时剧烈跳变，常是振动削波或高度耦合征兆）；`MX/MY/MZ` 为 EKF 估计的机体系磁场偏移，配合 `MN/ME/MD` 与 `MAG` 可排查罗盘干扰与校准问题。
<!-- MANUAL-NOTES:END -->
