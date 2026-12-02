# PIDY · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `PIDY`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `PIDY`，不会再按第 2 列拆分。
- **源码说明**: Proportional/Integral/Derivative gain values for Yaw rate
- **所属专题**: [05 · 姿态/角速度/位置PID控制](../topics/05_attitude_rate_pid.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `Tar` | `f` (float) | - | - | desired value |
| `Act` | `f` (float) | - | - | achieved value |
| `Err` | `f` (float) | - | - | error between target and achieved |
| `P` | `f` (float) | - | - | proportional part of PID |
| `I` | `f` (float) | - | - | integral part of PID |
| `D` | `f` (float) | - | - | derivative part of PID |
| `FF` | `f` (float) | - | - | controller feed-forward portion of response |
| `DFF` | `f` (float) | - | - | controller derivative feed-forward portion of response |
| `Dmod` | `f` (float) | - | - | scaler applied to D gain to reduce limit cycling |
| `SRate` | `f` (float) | - | - | slew rate used in slew limiter |
| `Flags` | `B` (uint8_t) | - | - | bitmask of PID state flags `[Bitmask: log_PID_Flags]` |

## 枚举与位掩码定义

### `Flags` (Bitmask: `log_PID_Flags`)

| 值 | 名称 | 说明 |
| :--- | :--- | :--- |
| `1` | `LIMIT` | true if the output is saturated, I term anti windup is active |
| `2` | `PD_SUM_LIMIT` | true if the PD sum limit is active |
| `4` | `RESET` | true if the controller was reset |
| `8` | `I_TERM_SET` | true if the I term has been set externally including reseting to 0 |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- Yaw 角速度环 PID 明细；常与 PyTool `E03_RAT_PID_Y.py`、`E06_ANG_P_Y.py` 配合分析偏航响应与反扭矩偏置（`I` 项长期偏大往往意味着电机安装倾斜或旋翼/尾桨配平偏置）。
<!-- MANUAL-NOTES:END -->
