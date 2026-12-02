# GPS · 可拆实例表（`GPS0`, `GPS1`, ...｜拆分键: `I`）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `GPS`
- **ArduPilotLog 表名规则**: 开启 `table_split` 时，ArduPilotLog 按第 2 列 `I` 的值拆分为 `GPS0`、`GPS1` 等独立表；关闭 `table_split` 时表名为 `GPS`。
- **源码说明**: Information received from GNSS systems attached to the autopilot
- **所属专题**: [04 · GPS/磁罗盘/气压/测距/光流/BCN](../topics/04_sensors_gps_mag.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `I` | `B` (uint8_t) | instance | - | GPS instance number |
| `Status` | `B` (uint8_t) | - | - | GPS Fix type; 2D fix, 3D fix etc. `[Enum: AP_GPS_FixType]` |
| `GMS` | `I` (uint32_t) | ms | - | milliseconds since start of GPS Week |
| `GWk` | `H` (uint16_t) | - | - | weeks since 5 Jan 1980 |
| `NSats` | `B` (uint8_t) | satellites | - | number of satellites visible |
| `HDop` | `c` (int16_t * 100) | - | DB/CSV 已自动 `/100.0`，勿再除 100 | horizontal dilution of precision |
| `Lat` | `L` (int32_t latitude/longitude) | deglatitude | 保持 raw `int32` (`deg * 1e7`) | latitude |
| `Lng` | `L` (int32_t latitude/longitude) | deglongitude | 保持 raw `int32` (`deg * 1e7`) | longitude |
| `Alt` | `e` (int32_t * 100) | m | DB/CSV 已自动 `/100.0`，勿再除 100 | altitude |
| `Spd` | `f` (float) | m/s | - | ground speed |
| `GCrs` | `f` (float) | degheading | - | ground course |
| `VZ` | `f` (float) | m/s | - | vertical speed |
| `Yaw` | `f` (float) | degheading | - | vehicle yaw |
| `U` | `B` (uint8_t) | - | - | boolean value indicating whether this GPS is in use |

## 枚举与位掩码定义

### `Status` (Enum: `AP_GPS_FixType`)

| 值 | 名称 | 说明 |
| :--- | :--- | :--- |
| `0` | `NO_GPS` | No GPS connected/detected |
| `1` | `NONE` | Receiving valid GPS messages but no lock |
| `2` | `FIX_2D` | Receiving valid messages and 2D lock |
| `3` | `FIX_3D` | Receiving valid messages and 3D lock |
| `4` | `DGPS` | Receiving valid messages and 3D lock with differential improvements |
| `5` | `RTK_FLOAT` | Receiving valid messages and 3D RTK Float |
| `6` | `RTK_FIXED` | Receiving valid messages and 3D RTK Fixed |
| `7` | `STATIC` | Receiving valid messages and static fixed, typically used for base stations |
| `8` | `PPP` | Receiving valid messages and improved with PPP |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 注意缩放差异：`HDop`（`c`）与 `Alt`（`e`）在 `.db`/`.csv` 里已除以 `100.0`；`Lat`/`Lng`（`L`）仍是 `deg * 1e7` 整型！
- 正常起飞定位条件一般要求 `Status >= 3 (FIX_3D)`、`NSats >= 8`、`HDop < 2.0`，且需结合 `GPA` 中的 `HAcc/SAcc` 与 `Delta`（采样间隔稳定性，正常 200ms/100ms 附近）判别 GPS Glitch。
<!-- MANUAL-NOTES:END -->
