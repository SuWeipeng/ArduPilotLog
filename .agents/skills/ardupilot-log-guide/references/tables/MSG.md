# MSG · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `MSG`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `MSG`，不会再按第 2 列拆分。
- **源码说明**: Textual messages
- **所属专题**: [01 · 事件/错误/模式/系统健康](../topics/01_events_err_mode.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `ID` | `B` (uint8_t) | - | - | identifier for chunks making up a message |
| `Seq` | `H` (uint16_t) | - | - | chunk sequence number within message identified by ID |
| `Message` | `Z` (char[64]) | - | - | message text |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- `MSG` 记录所有发往地面站/日志的文本提示（PreArm 拒绝原因、EKF3 初始化完成/源切换、GPS 信息、Failsafe 提示、固件启动横幅等），是最直观的时间线锚点。超过 64 字节的长消息会按同 `ID`、递增 `Seq` 分片。
<!-- MANUAL-NOTES:END -->
