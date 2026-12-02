# RFND · 可拆实例表（`RFND0`, `RFND1`, ...｜拆分键: `Instance`）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `RFND`
- **ArduPilotLog 表名规则**: 开启 `table_split` 时，ArduPilotLog 按第 2 列 `Instance` 的值拆分为 `RFND0`、`RFND1` 等独立表；关闭 `table_split` 时表名为 `RFND`。
- **源码说明**: Rangefinder sensor information
- **所属专题**: [04 · GPS/磁罗盘/气压/测距/光流/BCN](../topics/04_sensors_gps_mag.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `Instance` | `B` (uint8_t) | instance | - | rangefinder instance number this data is from |
| `Dist` | `f` (float) | m | - | Reported distance from sensor |
| `Stat` | `B` (uint8_t) | - | - | Sensor state `[Enum: RangeFinder::Status]` |
| `Orient` | `B` (uint8_t) | - | - | Sensor orientation `[Enum: Rotation]` |
| `Quality` | `b` (int8_t) | % | - | Signal quality. -1 means invalid, 0 is no signal, 100 is perfect signal |
| `Temp` | `f` (float) | degC | - | Temperature of the fluid (air or water) the rangefinder measures through, not the sensor internal temperature |

## 枚举与位掩码定义

### `Stat` (Enum: `RangeFinder::Status`)

| 值 | 名称 | 说明 |
| :--- | :--- | :--- |
| `0` | `NotConnected` | 未连接 |
| `1` | `NoData` | 无数据 |
| `2` | `OutOfRangeLow` | 低于最小量程 |
| `3` | `OutOfRangeHigh` | 超出最大量程 |
| `4` | `Good` | 有效读数 |
| `5` | `PoweredDown` | 已断电 |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 定高/避障检查重点看 `Stat == 4 (Good)` 与 `Orient`（对地测距通常是 `25=ROTATION_PITCH_270`）；若低空突然掉到 `Stat=3` 或 `Dist` 跳变，常导致 `CTUN.SAlt` 异常、地形跟随猛拉升或误判落地。
<!-- MANUAL-NOTES:END -->
