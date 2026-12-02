# XKF4 · 可拆实例表（`XKF40`, `XKF41`, ...｜拆分键: `C`）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `XKF4`
- **ArduPilotLog 表名规则**: 开启 `table_split` 时，ArduPilotLog 按第 2 列 `C` 的值拆分为 `XKF40`、`XKF41` 等独立表；关闭 `table_split` 时表名为 `XKF4`。
- **源码说明**: EKF3 variances.  SV, SP, SH and SM are probably best described as 'Squared Innovation Test Ratios' where values <1 tells us the measurement was accepted and >1 tells us it was rejected. They represent the square of the (innovation / maximum allowed innovation) where the innovation is the difference between predicted and measured value and the maximum allowed innovation is determined from the uncertainty of the measurement, uncertainty of the prediction and scaled using the number of standard deviations set by the innovation gate parameter for that measurement, eg EK3_MAG_I_GATE, EK3_HGT_I_GATE, etc
- **所属专题**: [03 · EKF/姿态/导航融合](../topics/03_ekf_nav.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `C` | `B` (uint8_t) | instance | - | EKF3 core this data is for |
| `SV` | `c` (int16_t * 100) | - | DB/CSV 已自动 `/100.0`，勿再除 100 | Square root of the velocity variance |
| `SP` | `c` (int16_t * 100) | - | DB/CSV 已自动 `/100.0`，勿再除 100 | Square root of the position variance |
| `SH` | `c` (int16_t * 100) | - | DB/CSV 已自动 `/100.0`，勿再除 100 | Square root of the height variance |
| `SM` | `c` (int16_t * 100) | - | DB/CSV 已自动 `/100.0`，勿再除 100 | Magnetic field variance |
| `SVT` | `c` (int16_t * 100) | - | DB/CSV 已自动 `/100.0`，勿再除 100 | Square root of the total airspeed variance |
| `errRP` | `f` (float) | - | - | Filtered error in roll/pitch estimate |
| `OFN` | `f` (float) | m | - | Most recent position reset (North component) |
| `OFE` | `f` (float) | m | - | Most recent position reset (East component) |
| `FS` | `H` (uint16_t) | - | - | Filter fault status `[Bitmask: NavFilterFaultBit]` |
| `TS` | `B` (uint8_t) | - | - | Filter timeout status bitmask (0:position measurement, 1:velocity measurement, 2:height measurement, 3:magnetometer measurement, 4:airspeed measurement, 5:drag measurement) |
| `SS` | `I` (uint32_t) | - | - | Filter solution status `[Bitmask: NavFilterStatusBit]` |
| `GPS` | `H` (uint16_t) | - | - | Filter GPS status |
| `PI` | `b` (int8_t) | - | - | Primary core index |

## 枚举与位掩码定义

### `FS` (Bitmask: `NavFilterFaultBit`)

| 值 | 名称 | 说明 |
| :--- | :--- | :--- |
| `1` | `BAD_QUATERNION` | 0 - quaternion attitude estimate is NaN |
| `2` | `BAD_VELOCITY` | 1 - velocity estimate is NaN |
| `4` | `BAD_XMAG` | 2 - X magnetometer measurement is bad |
| `8` | `BAD_YMAG` | 3 - Y magnetometer measurement is bad |
| `16` | `BAD_ZMAG` | 4 - Z magnetometer measurement is bad |
| `32` | `BAD_AIRSPEED` | 5 - airspeed measurement is bad |
| `64` | `BAD_SIDESLIP` | 6 - synthetic sideslip measurement is bad |
| `128` | `NOT_INITIALISED` | 7 - filter states have not been initialised |

### `SS` (Bitmask: `NavFilterStatusBit`)

| 值 | 名称 | 说明 |
| :--- | :--- | :--- |
| `1` | `ATTITUDE_VALID` | attitude estimate valid |
| `2` | `HORIZ_VEL` | horizontal velocity estimate valid |
| `4` | `VERT_VEL` | vertical velocity estimate valid |
| `8` | `HORIZ_POS_REL` | relative horizontal position estimate valid |
| `16` | `HORIZ_POS_ABS` | absolute horizontal position estimate valid |
| `32` | `VERT_POS` | vertical position estimate valid |
| `64` | `TERRAIN_ALT` | terrain height estimate valid |
| `128` | `CONST_POS_MODE` | in constant position mode |
| `256` | `PRED_HORIZ_POS_REL` | expected good relative horizontal position estimate - used before takeoff |
| `512` | `PRED_HORIZ_POS_ABS` | expected good absolute horizontal position estimate - used before takeoff |
| `1024` | `TAKEOFF_DETECTED` | optical flow takeoff has been detected |
| `2048` | `TAKEOFF_EXPECTED` | compensating for baro errors during takeoff |
| `4096` | `TOUCHDOWN_EXPECTED` | compensating for baro errors during touchdown |
| `8192` | `USING_GPS` | using GPS position |
| `16384` | `GPS_GLITCHING` | GPS glitching is affecting navigation accuracy |
| `32768` | `GPS_QUALITY_GOOD` | can use GPS for navigation |
| `65536` | `INITALIZED` | has ever been healthy |
| `131072` | `REJECTING_AIRSPEED` | rejecting airspeed data |
| `262144` | `DEAD_RECKONING` | dead reckoning (e.g. no position or velocity source) |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- **EKF 健康最核心的表**：
  - `SV`（速度）、`SP`（位置）、`SH`（高度）、`SM`（磁力计）：常态 `< 0.5`；`>= 1.0` 表示该观测量超出创新门限被**拒绝融合**，持续 `> 1.0` 会触发 `TS` 超时标志或 EKF Failsafe。
  - `PI` 表示当前激活为主核的 EKF 核心编号（0/1/2）；`OFN/OFE` 发生跳变说明触发过位置重置（如 GPS Glitch 恢复或切换源）。
  - `SS` 里的 `16384(GPS_GLITCHING)` 和 `262144(DEAD_RECKONING)` 是定位失效的关键标志位。
<!-- MANUAL-NOTES:END -->
