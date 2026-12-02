# EV · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `EV`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `EV`，不会再按第 2 列拆分。
- **源码说明**: Specifically coded event messages
- **所属专题**: [01 · 事件/错误/模式/系统健康](../topics/01_events_err_mode.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `Id` | `B` (uint8_t) | - | - | Event identifier `[Enum: LogEvent]` |

## 枚举与位掩码定义

### `Id` (Enum: `LogEvent`)

| 值 | 名称 | 说明 |
| :--- | :--- | :--- |
| `10` | `ARMED` | 解锁 |
| `11` | `DISARMED` | 上锁 |
| `15` | `AUTO_ARMED` | 自动解锁 |
| `17` | `LAND_COMPLETE_MAYBE` | 疑似着陆完成 |
| `18` | `LAND_COMPLETE` | 确认着陆完成 |
| `19` | `LOST_GPS` | GPS 丢失 |
| `21` | `FLIP_START` |  |
| `22` | `FLIP_END` |  |
| `25` | `SET_HOME` | 设置 Home 点 |
| `26` | `SET_SIMPLE_ON` |  |
| `27` | `SET_SIMPLE_OFF` |  |
| `28` | `NOT_LANDED` | 离地判定 |
| `29` | `SET_SUPERSIMPLE_ON` |  |
| `30` | `AUTOTUNE_INITIALISED` |  |
| `31` | `AUTOTUNE_OFF` |  |
| `32` | `AUTOTUNE_RESTART` |  |
| `33` | `AUTOTUNE_SUCCESS` |  |
| `34` | `AUTOTUNE_FAILED` |  |
| `35` | `AUTOTUNE_REACHED_LIMIT` |  |
| `36` | `AUTOTUNE_PILOT_TESTING` |  |
| `37` | `AUTOTUNE_SAVEDGAINS` |  |
| `38` | `SAVE_TRIM` |  |
| `39` | `SAVEWP_ADD_WP` |  |
| `41` | `FENCE_ENABLE` |  |
| `42` | `FENCE_DISABLE` |  |
| `43` | `ACRO_TRAINER_OFF` |  |
| `44` | `ACRO_TRAINER_LEVELING` |  |
| `45` | `ACRO_TRAINER_LIMITED` |  |
| `46` | `GRIPPER_GRAB` |  |
| `47` | `GRIPPER_RELEASE` |  |
| `49` | `PARACHUTE_DISABLED` |  |
| `50` | `PARACHUTE_ENABLED` |  |
| `51` | `PARACHUTE_RELEASED` |  |
| `52` | `LANDING_GEAR_DEPLOYED` |  |
| `53` | `LANDING_GEAR_RETRACTED` |  |
| `54` | `MOTORS_EMERGENCY_STOPPED` | 电机急停 |
| `55` | `MOTORS_EMERGENCY_STOP_CLEARED` |  |
| `56` | `MOTORS_INTERLOCK_DISABLED` | 电机互锁禁用 |
| `57` | `MOTORS_INTERLOCK_ENABLED` | 电机互锁使能 |
| `58` | `ROTOR_RUNUP_COMPLETE` | 直升机主旋翼升速完成 |
| `59` | `ROTOR_SPEED_BELOW_CRITICAL` | 直升机转速低于临界值 |
| `60` | `EKF_ALT_RESET` | EKF 高度重置 |
| `61` | `LAND_CANCELLED_BY_PILOT` |  |
| `62` | `EKF_YAW_RESET` | EKF 航向重置（需重点核对罗盘/GSF） |
| `63` | `AVOIDANCE_ADSB_ENABLE` |  |
| `64` | `AVOIDANCE_ADSB_DISABLE` |  |
| `65` | `AVOIDANCE_PROXIMITY_ENABLE` |  |
| `66` | `AVOIDANCE_PROXIMITY_DISABLE` |  |
| `67` | `GPS_PRIMARY_CHANGED` | 主 GPS 切换 |
| `71` | `ZIGZAG_STORE_A` |  |
| `72` | `ZIGZAG_STORE_B` |  |
| `73` | `LAND_REPO_ACTIVE` |  |
| `74` | `STANDBY_ENABLE` |  |
| `75` | `STANDBY_DISABLE` |  |
| `76` | `FENCE_ALT_MAX_ENABLE` |  |
| `77` | `FENCE_ALT_MAX_DISABLE` |  |
| `78` | `FENCE_CIRCLE_ENABLE` |  |
| `79` | `FENCE_CIRCLE_DISABLE` |  |
| `80` | `FENCE_ALT_MIN_ENABLE` |  |
| `81` | `FENCE_ALT_MIN_DISABLE` |  |
| `82` | `FENCE_POLYGON_ENABLE` |  |
| `83` | `FENCE_POLYGON_DISABLE` |  |
| `85` | `EK3_SOURCES_SET_TO_PRIMARY` | 切换到主融合源 |
| `86` | `EK3_SOURCES_SET_TO_SECONDARY` | 切换到备融合源 |
| `87` | `EK3_SOURCES_SET_TO_TERTIARY` | 切换到第三融合源 |
| `90` | `AIRSPEED_PRIMARY_CHANGED` |  |
| `163` | `SURFACED` |  |
| `164` | `NOT_SURFACED` |  |
| `165` | `BOTTOMED` |  |
| `166` | `NOT_BOTTOMED` |  |
| `167` | `EKF_MAG_OFFSETS_SAVED` | 上锁时保存 EKF 学习的罗盘偏置 |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- `EV` 虽第 2 列叫 `Id`，但在 `APLDataCache.cpp` 中被**显式排除在分表之外**，永远是单表 `EV`。
- 排查飞行时间线必看：`10(ARMED)` → `28(NOT_LANDED)` → `18(LAND_COMPLETE)` → `11(DISARMED)`。
- 飞行中若出现 `62(EKF_YAW_RESET)` 或 `60(EKF_ALT_RESET)`，应立即结合 `XKF3/XKF4/MAG/BARO` 判断是否发生异常重对齐。
<!-- MANUAL-NOTES:END -->
