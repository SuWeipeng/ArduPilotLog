# ORGN · 可拆实例表（`ORGN0`, `ORGN1`, ...｜拆分键: `Type`）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `ORGN`
- **ArduPilotLog 表名规则**: 开启 `table_split` 时，ArduPilotLog 按第 2 列 `Type` 的值拆分为 `ORGN0`、`ORGN1` 等独立表；关闭 `table_split` 时表名为 `ORGN`。
- **源码说明**: Vehicle navigation origin or other notable position
- **所属专题**: [01 · 事件/错误/模式/系统健康](../topics/01_events_err_mode.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `Type` | `B` (uint8_t) | instance | - | Position type `[Enum: AP_AHRS::LogOriginType]` |
| `Lat` | `L` (int32_t latitude/longitude) | deglatitude | 保持 raw `int32` (`deg * 1e7`) | Position latitude |
| `Lng` | `L` (int32_t latitude/longitude) | deglongitude | 保持 raw `int32` (`deg * 1e7`) | Position longitude |
| `Alt` | `e` (int32_t * 100) | m | DB/CSV 已自动 `/100.0`，勿再除 100 | Position altitude |

## 枚举与位掩码定义

### `Type` (Enum: `AP_AHRS::LogOriginType`)

| 值 | 名称 | 说明 |
| :--- | :--- | :--- |
| `0` | `ekf_origin` | EKF 导航原点 |
| `1` | `ahrs_home` | Home 点（返航点） |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 分表后：`ORGN0` = `ekf_origin`（EKF 局部坐标 `PN/PE/PD` 的零点），`ORGN1` = `ahrs_home`（返航点）；注意 `Lat/Lng` 为 `int32 * 1e7`，`Alt` 已除以 `100.0`。
<!-- MANUAL-NOTES:END -->
