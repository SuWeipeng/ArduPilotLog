# PARM · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `PARM`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `PARM`，不会再按第 2 列拆分。
- **源码说明**: parameter value
- **所属专题**: [01 · 事件/错误/模式/系统健康](../topics/01_events_err_mode.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `Name` | `N` (char[16]) | - | - | parameter name |
| `Value` | `f` (float) | - | - | parameter value |
| `Default` | `f` (float) | - | - | default parameter value for this board and config |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 既包含开机时记录的全量参数快照，也包含**飞行中每次改参（GCS 调参或 In-Flight Tuning）的新值行**；同一个参数如果出现多条，按 `TimeUS` 顺序看即可追踪飞行中是否改过参。
- 对比 `Value != Default` 可快速筛出相对出厂默认配置改过的所有参数；常用 PyTool 脚本：`C01_get_param.py`、`C03_bitmask_params.py`。
<!-- MANUAL-NOTES:END -->
