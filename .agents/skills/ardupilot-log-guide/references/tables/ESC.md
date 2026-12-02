# ESC · 可拆实例表（`ESC0`, `ESC1`, ...｜拆分键: `Instance`）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `ESC`
- **ArduPilotLog 表名规则**: 开启 `table_split` 时，ArduPilotLog 按第 2 列 `Instance` 的值拆分为 `ESC0`、`ESC1` 等独立表；关闭 `table_split` 时表名为 `ESC`。
- **源码说明**: Feedback received from ESCs
- **所属专题**: [06 · 电池/遥控/舵机电机/ESC/CAN](../topics/06_power_rc_esc_can.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | microseconds since system startup |
| `Instance` | `B` (uint8_t) | instance | - | ESC instance number |
| `RPM` | `f` (float) | rpm | - | reported motor rotation rate |
| `RawRPM` | `f` (float) | rpm | - | reported motor rotation rate without slew adjustment |
| `Volt` | `f` (float) | V | - | Perceived input voltage for the ESC |
| `Curr` | `f` (float) | A | - | Perceived current through the ESC |
| `Temp` | `c` (int16_t * 100) | degC | DB/CSV 已自动 `/100.0`，勿再除 100 | ESC temperature in centi-degrees C |
| `CTot` | `f` (float) | mAh | - | current consumed total mAh |
| `MotTemp` | `c` (int16_t * 100) | degC | DB/CSV 已自动 `/100.0`，勿再除 100 | measured motor temperature in centi-degrees C |
| `Err` | `f` (float) | % | - | error rate |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 多电调对比 `ESC0..ESCn` 的 `RPM`、`Curr`、`Temp` 与 `Err`（DShot/DroneCAN 遥测误码率），能直接定位单路动力异常、电调过热或通信丢包。
<!-- MANUAL-NOTES:END -->
