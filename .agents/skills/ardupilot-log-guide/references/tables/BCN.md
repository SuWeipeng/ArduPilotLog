# BCN · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `BCN`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `BCN`，不会再按第 2 列拆分。
- **源码说明**: Beacon information
- **所属专题**: [04 · GPS/磁罗盘/气压/测距/光流/BCN](../topics/04_sensors_gps_mag.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `Health` | `B` (uint8_t) | - | - | True if beacon sensor is healthy |
| `Cnt` | `B` (uint8_t) | - | - | Number of beacons being used |
| `D0` | `f` (float) | m | - | Distance to first beacon |
| `D1` | `f` (float) | m | - | Distance to second beacon |
| `D2` | `f` (float) | m | - | Distance to third beacon |
| `D3` | `f` (float) | m | - | Distance to fourth beacon |
| `PosX` | `f` (float) | m | - | Calculated beacon position, x-axis (before BCN_ORIENT_YAW correction) |
| `PosY` | `f` (float) | m | - | Calculated beacon position, y-axis (before BCN_ORIENT_YAW correction) |
| `PosZ` | `f` (float) | m | - | Calculated beacon position, z-axis |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 注意 `PosX/PosY` 是**应用 `BCN_ORIENT_YAW` 旋转修正之前**的信标局部坐标系坐标；标定与检查请配合 PyTool `E17_BCN.py` 及 `doc/06_bcn_orient_yaw_calibration.md`。
<!-- MANUAL-NOTES:END -->
