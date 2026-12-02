# CANS · 可拆实例表（`CANS0`, `CANS1`, ...｜拆分键: `I`）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `CANS`
- **ArduPilotLog 表名规则**: 开启 `table_split` 时，ArduPilotLog 按第 2 列 `I` 的值拆分为 `CANS0`、`CANS1` 等独立表；关闭 `table_split` 时表名为 `CANS`。
- **源码说明**: CAN Bus Statistics
- **所属专题**: [06 · 电池/遥控/舵机电机/ESC/CAN](../topics/06_power_rc_esc_can.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `I` | `B` (uint8_t) | instance | - | driver index |
| `T` | `I` (uint32_t) | - | - | transmit success count |
| `Trq` | `I` (uint32_t) | - | - | transmit request count |
| `Trej` | `I` (uint32_t) | - | - | transmit reject count |
| `Tov` | `I` (uint32_t) | - | - | transmit overflow count |
| `Tto` | `I` (uint32_t) | - | - | transmit timeout count |
| `Tab` | `I` (uint32_t) | - | - | transmit abort count |
| `R` | `I` (uint32_t) | - | - | receive count |
| `Rov` | `I` (uint32_t) | - | - | receive overflow count |
| `Rer` | `I` (uint32_t) | - | - | receive error count |
| `Bo` | `I` (uint32_t) | - | - | bus offset error count |
| `Etx` | `I` (uint32_t) | - | - | ESC successful send count |
| `Stx` | `I` (uint32_t) | - | - | Servo successful send count |
| `Ftx` | `I` (uint32_t) | - | - | ESC/Servo failed-to-send count |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- CAN 总线健康核心看错帧/溢出/超时计数：`Trej`、`Tov`、`Tto`、`Tab`、`Rov`、`Rer`、`Bo`、`Ftx` 正常均应长期为 `0` 或不递增；若 `Rer`/`Bo`/`Ftx` 增长，优先排查总线终端电阻、线束接触与波特率负载。
<!-- MANUAL-NOTES:END -->
