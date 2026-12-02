# ARM · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `ARM`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `ARM`，不会再按第 2 列拆分。
- **源码说明**: Arming status changes
- **所属专题**: [01 · 事件/错误/模式/系统健康](../topics/01_events_err_mode.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `ArmState` | `B` (uint8_t) | - | - | true if vehicle is now armed |
| `ArmChecks` | `I` (uint32_t) | - | - | arming bitmask at time of arming `[Bitmask: AP_Arming::Check]` |
| `Forced` | `B` (uint8_t) | - | - | true if arm/disarm was forced |
| `Method` | `B` (uint8_t) | - | - | method used for arming `[Enum: AP_Arming::Method]` |

## 枚举与位掩码定义

### `ArmChecks` (Bitmask: `AP_Arming::Check`)

| 值 | 名称 | 说明 |
| :--- | :--- | :--- |
| `2` | `BARO` |  |
| `4` | `COMPASS` |  |
| `8` | `GPS` |  |
| `16` | `INS` |  |
| `32` | `PARAMETERS` |  |
| `64` | `RC` |  |
| `128` | `VOLTAGE` |  |
| `256` | `BATTERY` |  |
| `512` | `AIRSPEED` |  |
| `1024` | `LOGGING` |  |
| `2048` | `SWITCH` |  |
| `4096` | `GPS_CONFIG` |  |
| `8192` | `SYSTEM` |  |
| `16384` | `MISSION` |  |
| `32768` | `RANGEFINDER` |  |
| `65536` | `CAMERA` |  |
| `131072` | `AUX_AUTH` |  |
| `262144` | `VISION` |  |
| `524288` | `FFT` |  |
| `1048576` | `OSD` |  |
| `2097152` | `CHECK_LAST` |  |

### `Method` (Enum: `AP_Arming::Method`)

| 值 | 名称 | 说明 |
| :--- | :--- | :--- |
| `0` | `RUDDER` |  |
| `1` | `MAVLINK` |  |
| `2` | `AUXSWITCH` |  |
| `3` | `MOTORTEST` |  |
| `4` | `SCRIPTING` |  |
| `5` | `TERMINATION` | only disarm uses this... |
| `6` | `CPUFAILSAFE` | only disarm uses this... |
| `7` | `BATTERYFAILSAFE` | only disarm uses this... |
| `8` | `SOLOPAUSEWHENLANDED` | only disarm uses this... |
| `9` | `AFS` | only disarm uses this... |
| `10` | `ADSBCOLLISIONACTION` | only disarm uses this... |
| `11` | `PARACHUTE_RELEASE` | only disarm uses this... |
| `12` | `CRASH` | only disarm uses this... |
| `13` | `LANDED` | only disarm uses this... |
| `14` | `MISSIONEXIT` | only disarm uses this... |
| `15` | `FENCEBREACH` | only disarm uses this... |
| `16` | `RADIOFAILSAFE` | only disarm uses this... |
| `17` | `DISARMDELAY` | only disarm uses this... |
| `18` | `GCSFAILSAFE` | only disarm uses this... |
| `19` | `TERRRAINFAILSAFE` | only disarm uses this... |
| `20` | `FAILSAFE_ACTION_TERMINATE` | only disarm uses this... |
| `21` | `TERRAINFAILSAFE` | only disarm uses this... |
| `22` | `MOTORDETECTDONE` | only disarm uses this... |
| `23` | `BADFLOWOFCONTROL` | only disarm uses this... |
| `24` | `EKFFAILSAFE` | only disarm uses this... |
| `25` | `GCS_FAILSAFE_SURFACEFAILED` | only disarm uses this... |
| `26` | `GCS_FAILSAFE_HOLDFAILED` | only disarm uses this... |
| `27` | `TAKEOFFTIMEOUT` | only disarm uses this... |
| `28` | `AUTOLANDED` | only disarm uses this... |
| `29` | `PILOT_INPUT_FAILSAFE` | only disarm uses this... |
| `30` | `TOYMODELANDTHROTTLE` | only disarm uses this... |
| `31` | `TOYMODELANDFORCE` | only disarm uses this... |
| `32` | `LANDING` | only disarm uses this... |
| `33` | `DEADRECKON_FAILSAFE` | only disarm uses this... |
| `34` | `BLACKBOX` |  |
| `35` | `DDS` |  |
| `36` | `AUTO_ARM_ONCE` |  |
| `37` | `TURTLE_MODE` |  |
| `38` | `TOYMODE` |  |
| `100` | `UNKNOWN` |  |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 查看上锁原因看 `ArmState=0` 那一行：`Method=12 (CRASH)`、`Method=13 (LANDED)`、`Method=2 (AUXSWITCH)` 等直接说明是正常落地自动上锁、摇杆/开关上锁，还是触发撞机/保护上锁；`Forced=1` 代表强制解锁或强制上锁。
<!-- MANUAL-NOTES:END -->
