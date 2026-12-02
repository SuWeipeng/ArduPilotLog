# ERR · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `ERR`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `ERR`，不会再按第 2 列拆分。
- **源码说明**: Specifically coded error messages
- **所属专题**: [01 · 事件/错误/模式/系统健康](../topics/01_events_err_mode.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `Subsys` | `B` (uint8_t) | - | - | Subsystem in which the error occurred `[Enum: LogErrorSubsystem]` |
| `ECode` | `B` (uint8_t) | - | - | Subsystem-specific error code |

## 枚举与位掩码定义

### `Subsys` (Enum: `LogErrorSubsystem`)

| 值 | 名称 | 说明 |
| :--- | :--- | :--- |
| `1` | `MAIN` |  |
| `2` | `RADIO` |  |
| `3` | `COMPASS` |  |
| `4` | `OPTFLOW` | not used |
| `5` | `FAILSAFE_RADIO` |  |
| `6` | `FAILSAFE_BATT` |  |
| `7` | `FAILSAFE_GPS` | not used |
| `8` | `FAILSAFE_GCS` |  |
| `9` | `FAILSAFE_FENCE` |  |
| `10` | `FLIGHT_MODE` |  |
| `11` | `GPS` |  |
| `12` | `CRASH_CHECK` |  |
| `13` | `FLIP` |  |
| `14` | `AUTOTUNE` | not used |
| `15` | `PARACHUTES` |  |
| `16` | `EKFCHECK` |  |
| `17` | `FAILSAFE_EKFINAV` |  |
| `18` | `BARO` |  |
| `19` | `CPU` |  |
| `20` | `FAILSAFE_ADSB` |  |
| `21` | `TERRAIN` |  |
| `22` | `NAVIGATION` |  |
| `23` | `FAILSAFE_TERRAIN` |  |
| `24` | `EKF_PRIMARY` |  |
| `25` | `THRUST_LOSS_CHECK` |  |
| `26` | `FAILSAFE_SENSORS` |  |
| `27` | `FAILSAFE_LEAK` |  |
| `28` | `PILOT_INPUT` |  |
| `29` | `FAILSAFE_VIBE` |  |
| `30` | `INTERNAL_ERROR` |  |
| `31` | `FAILSAFE_DEADRECKON` |  |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- `ERR` 记录飞控内部触发的错误事件；常见 `ECode` 含义通常是 `1=触发/故障`、`0=恢复/清除`（如 Failsafe 类），具体子系统（如 `16=EKFCHECK`、`24=EKF_PRIMARY`、`12=CRASH_CHECK`、`25=THRUST_LOSS_CHECK`）建议配合同时间戳附近的 `MSG` 文本一起看。
- `24 (EKF_PRIMARY)` 出现说明发生过主 EKF 核心切换，务必检查 `XKF4.PI` 与多核 `XKF1~4` 差异。
<!-- MANUAL-NOTES:END -->
