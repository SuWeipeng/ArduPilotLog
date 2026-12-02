# PRX · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `PRX`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `PRX`，不会再按第 2 列拆分。
- **源码说明**: Proximity Filtered sensor data
- **所属专题**: [07 · 航点任务/避障/围栏/精准降落](../topics/07_mission_fence_land.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `Layer` | `B` (uint8_t) | instance | - | Pitch(instance) at which the obstacle is at. 0th layer {-75,-45} degrees. 1st layer {-45,-15} degrees. 2nd layer {-15, 15} degrees. 3rd layer {15, 45} degrees. 4th layer {45,75} degrees. Minimum distance in each layer will be logged. |
| `He` | `B` (uint8_t) | - | - | True if proximity sensor is healthy |
| `D0` | `f` (float) | m | - | Nearest object in sector surrounding 0-degrees |
| `D45` | `f` (float) | m | - | Nearest object in sector surrounding 45-degrees |
| `D90` | `f` (float) | m | - | Nearest object in sector surrounding 90-degrees |
| `D135` | `f` (float) | m | - | Nearest object in sector surrounding 135-degrees |
| `D180` | `f` (float) | m | - | Nearest object in sector surrounding 180-degrees |
| `D225` | `f` (float) | m | - | Nearest object in sector surrounding 225-degrees |
| `D270` | `f` (float) | m | - | Nearest object in sector surrounding 270-degrees |
| `D315` | `f` (float) | m | - | Nearest object in sector surrounding 315-degrees |
| `DUp` | `f` (float) | m | - | Nearest object in upwards direction |
| `CAn` | `f` (float) | degheading | - | Angle to closest object |
| `CDis` | `f` (float) | m | - | Distance to closest object |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 注意第 2 列是 `Layer`（不在 `APLDataCache.cpp` 分表键里），因此固定为 `PRX`，多俯仰层共用同一张表，分析时按 `Layer` 过滤。
<!-- MANUAL-NOTES:END -->
