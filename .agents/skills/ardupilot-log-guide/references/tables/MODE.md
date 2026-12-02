# MODE · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `MODE`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `MODE`，不会再按第 2 列拆分。
- **源码说明**: vehicle control mode information
- **所属专题**: [01 · 事件/错误/模式/系统健康](../topics/01_events_err_mode.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `Mode` | `M` (uint8_t flight mode) | - | - | vehicle-specific mode number |
| `ModeNum` | `B` (uint8_t) | - | - | alias for Mode |
| `Rsn` | `B` (uint8_t) | - | - | reason for entering this mode; enumeration value `[Enum: ModeReason]` |

## 枚举与位掩码定义

### `Rsn` (Enum: `ModeReason`)

| 值 | 名称 | 说明 |
| :--- | :--- | :--- |
| `0` | `UNKNOWN` |  |
| `1` | `RC_COMMAND` |  |
| `2` | `GCS_COMMAND` |  |
| `3` | `RADIO_FAILSAFE` |  |
| `4` | `BATTERY_FAILSAFE` |  |
| `5` | `GCS_FAILSAFE` |  |
| `6` | `EKF_FAILSAFE` |  |
| `7` | `GPS_GLITCH` |  |
| `8` | `MISSION_END` |  |
| `9` | `THROTTLE_LAND_ESCAPE` |  |
| `10` | `FENCE_BREACHED` |  |
| `11` | `TERRAIN_FAILSAFE` |  |
| `12` | `BRAKE_TIMEOUT` |  |
| `13` | `FLIP_COMPLETE` |  |
| `14` | `AVOIDANCE` |  |
| `15` | `AVOIDANCE_RECOVERY` |  |
| `16` | `THROW_COMPLETE` |  |
| `17` | `TERMINATE` |  |
| `18` | `TOY_MODE` |  |
| `19` | `CRASH_FAILSAFE` |  |
| `20` | `SOARING_FBW_B_WITH_MOTOR_RUNNING` |  |
| `21` | `SOARING_THERMAL_DETECTED` |  |
| `22` | `SOARING_THERMAL_ESTIMATE_DETERIORATED` |  |
| `23` | `VTOL_FAILED_TRANSITION` |  |
| `24` | `VTOL_FAILED_TAKEOFF` |  |
| `25` | `FAILSAFE` | general failsafes, prefer specific failsafes over this as much as possible |
| `26` | `INITIALISED` |  |
| `27` | `SURFACE_COMPLETE` |  |
| `28` | `BAD_DEPTH` |  |
| `29` | `LEAK_FAILSAFE` |  |
| `30` | `SERVOTEST` |  |
| `31` | `STARTUP` |  |
| `32` | `SCRIPTING` |  |
| `33` | `UNAVAILABLE` |  |
| `34` | `AUTOROTATION_START` |  |
| `35` | `AUTOROTATION_BAILOUT` |  |
| `36` | `SOARING_ALT_TOO_HIGH` |  |
| `37` | `SOARING_ALT_TOO_LOW` |  |
| `38` | `SOARING_DRIFT_EXCEEDED` |  |
| `39` | `RTL_COMPLETE_SWITCHING_TO_VTOL_LAND_RTL` |  |
| `40` | `RTL_COMPLETE_SWITCHING_TO_FIXEDWING_AUTOLAND` |  |
| `41` | `MISSION_CMD` |  |
| `42` | `FRSKY_COMMAND` |  |
| `43` | `FENCE_RETURN_PREVIOUS_MODE` |  |
| `44` | `QRTL_INSTEAD_OF_RTL` |  |
| `45` | `AUTO_RTL_EXIT` |  |
| `46` | `LOITER_ALT_REACHED_QLAND` |  |
| `47` | `LOITER_ALT_IN_VTOL` |  |
| `48` | `RADIO_FAILSAFE_RECOVERY` |  |
| `49` | `QLAND_INSTEAD_OF_RTL` |  |
| `50` | `DEADRECKON_FAILSAFE` |  |
| `51` | `MODE_TAKEOFF_FAILSAFE` |  |
| `52` | `DDS_COMMAND` |  |
| `53` | `AUX_FUNCTION` |  |
| `54` | `FIXED_WING_AUTOLAND` |  |
| `55` | `FENCE_REENABLE` |  |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- Copter 常用 `ModeNum`: `0=Stabilize`, `2=AltHold`, `3=Auto`, `4=Guided`, `5=Loiter`, `6=RTL`, `9=Land`, `16=PosHold`, `17=Brake`, `21=SmartRTL`。
- **`Rsn` 字段极其关键**：直接区分是飞手主动拨杆（`1=RC_COMMAND`）、地面站指令（`2=GCS_COMMAND`）还是失效保护切入（`3=RADIO_FAILSAFE`、`4=BATTERY_FAILSAFE`、`6=EKF_FAILSAFE`、`10=FENCE_BREACHED` 等）。
<!-- MANUAL-NOTES:END -->
