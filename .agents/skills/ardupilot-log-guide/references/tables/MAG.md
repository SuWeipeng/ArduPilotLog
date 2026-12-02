# MAG · 可拆实例表（`MAG0`, `MAG1`, ...｜拆分键: `I`）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `MAG`
- **ArduPilotLog 表名规则**: 开启 `table_split` 时，ArduPilotLog 按第 2 列 `I` 的值拆分为 `MAG0`、`MAG1` 等独立表；关闭 `table_split` 时表名为 `MAG`。
- **源码说明**: Information received from compasses
- **所属专题**: [04 · GPS/磁罗盘/气压/测距/光流/BCN](../topics/04_sensors_gps_mag.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `I` | `B` (uint8_t) | instance | - | magnetometer sensor instance number |
| `MagX` | `h` (int16_t) | mGauss | - | magnetic field strength in body frame |
| `MagY` | `h` (int16_t) | mGauss | - | magnetic field strength in body frame |
| `MagZ` | `h` (int16_t) | mGauss | - | magnetic field strength in body frame |
| `OfsX` | `h` (int16_t) | mGauss | - | magnetic field offset in body frame |
| `OfsY` | `h` (int16_t) | mGauss | - | magnetic field offset in body frame |
| `OfsZ` | `h` (int16_t) | mGauss | - | magnetic field offset in body frame |
| `MOX` | `h` (int16_t) | mGauss | - | motor interference magnetic field offset in body frame |
| `MOY` | `h` (int16_t) | mGauss | - | motor interference magnetic field offset in body frame |
| `MOZ` | `h` (int16_t) | mGauss | - | motor interference magnetic field offset in body frame |
| `Health` | `B` (uint8_t) | - | - | true if the compass is considered healthy |
| `S` | `I` (uint32_t) | μs | - | time measurement was taken |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 判断罗盘是否受大电流/电机磁干扰：**计算模长 `|Mag| = sqrt(MagX² + MagY² + MagZ²)`**，看是否随 `BAT.Curr` / 油门同步剧烈波动，同时对照 PyTool `E14_MAG_REVIEW.py` 与 `doc/02_compass_interference_judgement.md` 区分“真·机体系磁干扰”与“姿态耦合/EKF 重对齐”。
<!-- MANUAL-NOTES:END -->
