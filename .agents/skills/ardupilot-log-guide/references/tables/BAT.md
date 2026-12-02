# BAT · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `BAT`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `BAT`，不会再按第 2 列拆分。
- **源码说明**: Gathered battery data
- **所属专题**: [06 · 电池/遥控/舵机电机/ESC/CAN](../topics/06_power_rc_esc_can.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `Inst` | `B` (uint8_t) | instance | - | battery instance number |
| `Volt` | `f` (float) | V | - | measured voltage |
| `VoltR` | `f` (float) | V | - | estimated resting voltage |
| `Curr` | `f` (float) | A | - | measured current |
| `CurrTot` | `f` (float) | mAh | - | consumed Ah, current * time |
| `EnrgTot` | `f` (float) | W.h | - | consumed Wh, energy this battery has expended |
| `Temp` | `c` (int16_t * 100) | degC | DB/CSV 已自动 `/100.0`，勿再除 100 | measured temperature |
| `Res` | `f` (float) | Ohm | - | estimated battery resistance |
| `RemPct` | `B` (uint8_t) | % | - | remaining percentage |
| `H` | `B` (uint8_t) | - | - | health |
| `SH` | `B` (uint8_t) | % | - | state of health percentage.  0 if unknown |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 注意 `BAT` 第 2 列名叫 `Inst`（不是 `Instance` 或 `I`），因此 `ArduPilotLog` **不拆表**；多块电池时需按 `Inst == 0/1` 过滤！
- 大电流拉升时看 `Volt` 压降幅度与 `Res`（内阻估计）；结合 `VoltR`（静息电压估计）判断电池是否老化或触发低压保护。
<!-- MANUAL-NOTES:END -->
