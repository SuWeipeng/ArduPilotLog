# MCU · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `MCU`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `MCU`，不会再按第 2 列拆分。
- **源码说明**: MCU voltage and temprature monitering
- **所属专题**: [01 · 事件/错误/模式/系统健康](../topics/01_events_err_mode.md), [06 · 电池/遥控/舵机电机/ESC/CAN](../topics/06_power_rc_esc_can.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `MTemp` | `f` (float) | degC | - | Temperature |
| `MVolt` | `f` (float) | V | - | Voltage |
| `MVmin` | `f` (float) | V | - | Voltage min |
| `MVmax` | `f` (float) | V | - | Voltage max |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- STM32/H7 芯片内部参考电压正常在 `3.25V ~ 3.35V`；若 `MVmin` 跌破 `3.1V` 或 `MTemp` 异常飙高，提示板载 LDO 供电异常或散热不良。
<!-- MANUAL-NOTES:END -->
