# AHR2 · 固定表名（不拆分（末尾数字是表名本身，不是实例号））

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `AHR2`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `AHR2`，不会再按第 2 列拆分。
- **源码说明**: Backup AHRS data
- **所属专题**: [03 · EKF/姿态/导航融合](../topics/03_ekf_nav.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `Roll` | `c` (int16_t * 100) | deg | DB/CSV 已自动 `/100.0`，勿再除 100 | Estimated roll |
| `Pitch` | `c` (int16_t * 100) | deg | DB/CSV 已自动 `/100.0`，勿再除 100 | Estimated pitch |
| `Yaw` | `C` (uint16_t * 100) | degheading | DB/CSV 已自动 `/100.0`，勿再除 100 | Estimated yaw |
| `Alt` | `f` (float) | m | - | Estimated altitude |
| `Lat` | `L` (int32_t latitude/longitude) | deglatitude | 保持 raw `int32` (`deg * 1e7`) | Estimated latitude |
| `Lng` | `L` (int32_t latitude/longitude) | deglongitude | 保持 raw `int32` (`deg * 1e7`) | Estimated longitude |
| `Q1` | `f` (float) | - | - | Estimated attitude quaternion component 1 |
| `Q2` | `f` (float) | - | - | Estimated attitude quaternion component 2 |
| `Q3` | `f` (float) | - | - | Estimated attitude quaternion component 3 |
| `Q4` | `f` (float) | - | - | Estimated attitude quaternion component 4 |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 备用姿态估计算法（DCM）输出，可用于和主 EKF（`ATT` / `XKF1`）交叉比对：当振动或磁干扰导致 EKF 姿态异常时，常可看到 `ATT` 与 `AHR2` 明显劈叉。
<!-- MANUAL-NOTES:END -->
