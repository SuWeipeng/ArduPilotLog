# CTUN · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `CTUN`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `CTUN`，不会再按第 2 列拆分。
- **源码说明**: Control Tuning information
- **所属专题**: [05 · 姿态/角速度/位置PID控制](../topics/05_attitude_rate_pid.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `ThI` | `f` (float) | - | - | throttle input |
| `ABst` | `f` (float) | - | - | angle boost |
| `ThO` | `f` (float) | - | - | throttle output |
| `ThH` | `f` (float) | - | - | calculated hover throttle |
| `DAlt` | `f` (float) | m | - | desired altitude |
| `Alt` | `f` (float) | m | - | achieved altitude |
| `BAlt` | `f` (float) | m | - | barometric altitude |
| `DSAlt` | `f` (float) | m | - | desired rangefinder altitude |
| `SAlt` | `f` (float) | m | - | achieved rangefinder altitude |
| `TAlt` | `f` (float) | m | - | terrain altitude |
| `DCRt` | `f` (float) | m/s | - | desired climb rate |
| `CRt` | `f` (float) | m/s | - | climb rate |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 定高与推重比检查核心表：对比 `ThO`（实际油门输出）和 `ThH`（估计悬停油门）；若悬停油门 `> 0.65` 说明载重偏大/动力余量不足，若 `ThO` 长期顶满而 `CRt` 不升反降说明推力不足或掉电。
- 同时对比 `DAlt`/`Alt`/`BAlt`（以及带测距时的 `DSAlt`/`SAlt`）可快速区分是“定高环没跟上”还是“传感器高度自身漂移”。
<!-- MANUAL-NOTES:END -->
