# XKF1 · 可拆实例表（`XKF10`, `XKF11`, ...｜拆分键: `C`）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `XKF1`
- **ArduPilotLog 表名规则**: 开启 `table_split` 时，ArduPilotLog 按第 2 列 `C` 的值拆分为 `XKF10`、`XKF11` 等独立表；关闭 `table_split` 时表名为 `XKF1`。
- **源码说明**: EKF3 estimator outputs
- **所属专题**: [03 · EKF/姿态/导航融合](../topics/03_ekf_nav.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `C` | `B` (uint8_t) | instance | - | EKF3 core this data is for |
| `Roll` | `c` (int16_t * 100) | deg | DB/CSV 已自动 `/100.0`，勿再除 100 | Estimated roll |
| `Pitch` | `c` (int16_t * 100) | deg | DB/CSV 已自动 `/100.0`，勿再除 100 | Estimated pitch |
| `Yaw` | `C` (uint16_t * 100) | degheading | DB/CSV 已自动 `/100.0`，勿再除 100 | Estimated yaw |
| `VN` | `f` (float) | m/s | - | Estimated velocity (North component) |
| `VE` | `f` (float) | m/s | - | Estimated velocity (East component) |
| `VD` | `f` (float) | m/s | - | Estimated velocity (Down component) |
| `dPD` | `f` (float) | m/s | - | Filtered derivative of vertical position (down) |
| `PN` | `f` (float) | m | - | Estimated distance from origin (North component) |
| `PE` | `f` (float) | m | - | Estimated distance from origin (East component) |
| `PD` | `f` (float) | m | - | Estimated distance from origin (Down component) |
| `GX` | `c` (int16_t * 100) | deg/s | DB/CSV 已自动 `/100.0`，勿再除 100 | Estimated gyro bias, X axis |
| `GY` | `c` (int16_t * 100) | deg/s | DB/CSV 已自动 `/100.0`，勿再除 100 | Estimated gyro bias, Y axis |
| `GZ` | `c` (int16_t * 100) | deg/s | DB/CSV 已自动 `/100.0`，勿再除 100 | Estimated gyro bias, Z axis |
| `OH` | `e` (int32_t * 100) | m | DB/CSV 已自动 `/100.0`，勿再除 100 | Height of origin above WGS-84 |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- **表名易混提示**：`1` 是源码基表名 `XKF1` 的一部分，分表后末尾的 `0/1/2` 才是核编号 `C`（即 `XKF10` = Core 0，`XKF11` = Core 1）。
- **`PD` 方向为 NED 向下为正**：上升时 `PD` 变负（常见相对高度 `Alt = -PD`），`VD < 0` 表示向上爬升。
- 多核交叉检查时对比 `XKF10` vs `XKF11` 的 `Roll/Pitch/Yaw` 与 `VN/VE/PD`，能直接看出哪颗 IMU 或哪个核心先发散；`GX/GY/GZ` 过大或剧烈漂移常与陀螺零偏异常/温漂/高振有关。
<!-- MANUAL-NOTES:END -->
