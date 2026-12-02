# L1F · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `L1F`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `L1F`，不会再按第 2 列拆分。
- **源码说明**: L1 fast per-cycle data, written at full loop rate when CC3_LOGFAST is enabled
- **所属专题**: [05 · 姿态/角速度/位置PID控制](../topics/05_attitude_rate_pid.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `ER` | `f` (float) | rad/s | - | roll prediction error |
| `EP` | `f` (float) | rad/s | - | pitch prediction error |
| `EY` | `f` (float) | rad/s | - | yaw prediction error |
| `BR` | `f` (float) | - | - | roll baseline rate controller output (without feed-forward) |
| `BP` | `f` (float) | - | - | pitch baseline rate controller output (without feed-forward) |
| `BY` | `f` (float) | - | - | yaw baseline rate controller output (without feed-forward) |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 仅当 `CC3_LOGFAST` 使能时以全主循环频率写入的高频 L1 日志；开启时注意检查 `DSF.Dp` 与 `PM.MaxT` 确认未压垮日志写卡。
<!-- MANUAL-NOTES:END -->
