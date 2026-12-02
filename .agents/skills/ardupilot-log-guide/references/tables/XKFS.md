# XKFS · 可拆实例表（`XKFS0`, `XKFS1`, ...｜拆分键: `C`）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `XKFS`
- **ArduPilotLog 表名规则**: 开启 `table_split` 时，ArduPilotLog 按第 2 列 `C` 的值拆分为 `XKFS0`、`XKFS1` 等独立表；关闭 `table_split` 时表名为 `XKFS`。
- **源码说明**: EKF3 sensor selection
- **所属专题**: [03 · EKF/姿态/导航融合](../topics/03_ekf_nav.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `C` | `B` (uint8_t) | instance | - | EKF3 core this data is for |
| `MI` | `B` (uint8_t) | - | - | compass selection index |
| `BI` | `B` (uint8_t) | - | - | barometer selection index |
| `GI` | `B` (uint8_t) | - | - | GPS selection index |
| `AI` | `B` (uint8_t) | - | - | airspeed selection index |
| `SS` | `B` (uint8_t) | - | - | Source Set (primary=0/secondary=1/tertiary=2) |
| `GPS_GTA` | `B` (uint8_t) | - | - | GPS good to align |
| `GPS_CHK_WAIT` | `B` (uint8_t) | - | - | Waiting for GPS checks to pass |
| `MAG_FUSION` | `B` (uint8_t) | - | - | Magnetometer fusion (0=not fusing/1=fuse yaw/2=fuse mag/3=fuse mag with yaw anchored) |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 直接回答“EKF 当前到底在用哪个传感器、处于哪套融合源”：`MI`（罗盘）、`BI`（气压计）、`GI`（GPS）、`SS`（0=Primary / 1=Secondary / 2=Tertiary）、`MAG_FUSION`（0=未融合磁力计 / 1=只融偏航 / 2=全磁向量融合 / 3=航向锚定下融合磁力计）。
<!-- MANUAL-NOTES:END -->
