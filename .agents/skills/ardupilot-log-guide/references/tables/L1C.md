# L1C · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `L1C`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `L1C`，不会再按第 2 列拆分。
- **源码说明**: L1 adaptive augmentation per axis data
- **所属专题**: [05 · 姿态/角速度/位置PID控制](../topics/05_attitude_rate_pid.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `DR` | `f` (float) | rad/s/s | - | roll disturbance angular acceleration estimate |
| `DP` | `f` (float) | rad/s/s | - | pitch disturbance angular acceleration estimate |
| `DY` | `f` (float) | rad/s/s | - | yaw disturbance angular acceleration estimate |
| `CR` | `f` (float) | - | - | roll correction output |
| `CP` | `f` (float) | - | - | pitch correction output |
| `CY` | `f` (float) | - | - | yaw correction output |
| `ER` | `f` (float) | rad/s | - | roll prediction error |
| `EP` | `f` (float) | rad/s | - | pitch prediction error |
| `EY` | `f` (float) | rad/s | - | yaw prediction error |
| `BR` | `f` (float) | - | - | roll baseline rate controller output (without feed-forward) |
| `BP` | `f` (float) | - | - | pitch baseline rate controller output (without feed-forward) |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 本地扩展的 L1 自适应控制增强日志：`DR/DP/DY` 为扰动角加速度估计，`CR/CP/CY` 为 L1 补偿输出，`ER/EP/EY` 为状态预测误差；配合 PyTool `A03_L1_ACC_IDENTIFY.py`、`A04_L1_EFFECT_REVIEW.py`、`A07_L1_MAXOUT_BUDGET.py`。
<!-- MANUAL-NOTES:END -->
