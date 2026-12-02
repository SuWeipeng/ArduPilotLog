# POS · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `POS`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `POS`，不会再按第 2 列拆分。
- **源码说明**: Canonical vehicle position
- **所属专题**: [03 · EKF/姿态/导航融合](../topics/03_ekf_nav.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `Lat` | `L` (int32_t latitude/longitude) | deglatitude | 保持 raw `int32` (`deg * 1e7`) | Canonical vehicle latitude |
| `Lng` | `L` (int32_t latitude/longitude) | deglongitude | 保持 raw `int32` (`deg * 1e7`) | Canonical vehicle longitude |
| `Alt` | `f` (float) | m | - | Canonical vehicle altitude |
| `RelHomeAlt` | `f` (float) | m | - | Canonical vehicle altitude relative to home |
| `RelOriginAlt` | `f` (float) | m | - | Canonical vehicle altitude relative to navigation origin |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 飞控主航迹与高度输出（融合后经纬度 + 海拔/相对 Home/相对 Origin 高度）；注意 `Lat/Lng` 为 `int32 * 1e7`。若要排查与原始 GNSS 偏差，可与 `GPS0` 叠图对比。
<!-- MANUAL-NOTES:END -->
