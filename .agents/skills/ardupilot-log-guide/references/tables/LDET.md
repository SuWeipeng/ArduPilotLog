# LDET · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `LDET`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `LDET`，不会再按第 2 列拆分。
- **源码说明**: Land Detector State
- **所属专题**: [01 · 事件/错误/模式/系统健康](../topics/01_events_err_mode.md), [07 · 航点任务/避障/围栏/精准降落](../topics/07_mission_fence_land.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `Flags` | `H` (uint16_t) | - | - | boolean state flags `[Bitmask: Copter::LandDetectorLoggingFlag]` |
| `Count` | `I` (uint32_t) | - | - | landing_detector pass count |

## 枚举与位掩码定义

### `Flags` (Bitmask: `Copter::LandDetectorLoggingFlag`)

| 值 | 名称 | 说明 |
| :--- | :--- | :--- |
| `1` | `LANDED` | 已着陆 |
| `2` | `LANDED_MAYBE` | 疑似着陆 |
| `4` | `LANDING` | 降落中 |
| `8` | `STANDBY_ACTIVE` | 待机模式激活 |
| `16` | `WOW` | Weight On Wheels |
| `32` | `RANGEFINDER_BELOW_2M` | 测距仪小于 2m |
| `64` | `DESCENT_RATE_LOW` | 下降率低 |
| `128` | `ACCEL_STATIONARY` | 加速度静止 |
| `256` | `LARGE_ANGLE_ERROR` | 姿态角误差大 |
| `512` | `MOTOR_AT_LOWER_LIMIT` | 电机处于下限 |
| `1024` | `THROTTLE_MIX_AT_MIN` | 油门混控处于最小 |
| `2048` | `LARGE_ANGLE_REQUEST` | 大角度请求 |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 排查“空中误上锁/落地不自动停桨”时必看：对照 `Flags` 里的 `128(ACCEL_STATIONARY)`、`64(DESCENT_RATE_LOW)`、`512(MOTOR_AT_LOWER_LIMIT)`、`1024(THROTTLE_MIX_AT_MIN)` 即可知道着陆检测器卡在哪个条件没满足，或为何误触发了 `LANDED`。
<!-- MANUAL-NOTES:END -->
