# PL · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `PL`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `PL`，不会再按第 2 列拆分。
- **源码说明**: Precision Landing messages
- **所属专题**: [07 · 航点任务/避障/围栏/精准降落](../topics/07_mission_fence_land.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `Heal` | `B` (uint8_t) | - | - | True if Precision Landing is healthy |
| `TAcq` | `B` (uint8_t) | - | - | True if landing target is detected |
| `pX` | `f` (float) | m | - | Target position relative to vehicle, X-Axis (0 if target not found) |
| `pY` | `f` (float) | m | - | Target position relative to vehicle, Y-Axis (0 if target not found) |
| `vX` | `f` (float) | m/s | - | Target velocity relative to vehicle, X-Axis (0 if target not found) |
| `vY` | `f` (float) | m/s | - | Target velocity relative to vehicle, Y-Axis (0 if target not found) |
| `mX` | `f` (float) | m | - | Target's relative to origin position as 3-D Vector, X-Axis |
| `mY` | `f` (float) | m | - | Target's relative to origin position as 3-D Vector, Y-Axis |
| `mZ` | `f` (float) | m | - | Target's relative to origin position as 3-D Vector, Z-Axis |
| `LastMeasMS` | `I` (uint32_t) | ms | - | Time when target was last detected |
| `EKFOutl` | `I` (uint32_t) | - | - | EKF's outlier count |
| `Est` | `B` (uint8_t) | - | - | Type of estimator used |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 精准降落诊断：`Heal=1` 且 `TAcq=1` 时才会向降落控制提供目标偏移 `pX/pY`；若 `EKFOutl` 持续增加，提示视觉/IRLock 靶标测量与机体系姿态/测距不自洽。
<!-- MANUAL-NOTES:END -->
