# DSF · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `DSF`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `DSF`，不会再按第 2 列拆分。
- **源码说明**: Onboard logging statistics
- **所属专题**: [01 · 事件/错误/模式/系统健康](../topics/01_events_err_mode.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `Dp` | `I` (uint32_t) | - | - | Number of times we rejected a write to the backend |
| `Blk` | `H` (uint16_t) | - | - | Current block number |
| `Bytes` | `I` (uint32_t) | B | - | Current write offset |
| `FMn` | `I` (uint32_t) | - | - | Minimum free space in write buffer in last time period |
| `FMx` | `I` (uint32_t) | - | - | Maximum free space in write buffer in last time period |
| `FAv` | `I` (uint32_t) | - | - | Average free space in write buffer in last time period |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- `Dp > 0` 表示发生过**丢日志消息**（写队列满被拒）；若 `FMn` 跌到接近 0，说明 SD 卡写速跟不上当前日志速率（常与高采样率 `ISBD` 或 `LOG_BITMASK` 全开有关，且常伴随 `PM.MaxT` 尖峰）。
<!-- MANUAL-NOTES:END -->
