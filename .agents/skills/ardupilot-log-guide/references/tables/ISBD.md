# ISBD · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `ISBD`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `ISBD`，不会再按第 2 列拆分。
- **源码说明**: InertialSensor Batch Logging Data
- **所属专题**: [02 · IMU/振动/FFT/陷波滤波](../topics/02_imu_vibe_fft.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `N` | `H` (uint16_t) | - | - | batch sequence number |
| `seqno` | `H` (uint16_t) | - | - | sample sequence number |
| `x` | `a` (int16_t[32]) | m/s/s | `.db` 展开为 32 列；PyTool 可按基名读 `(n, 32)` | x-axis sample value |
| `y` | `a` (int16_t[32]) | m/s/s | `.db` 展开为 32 列；PyTool 可按基名读 `(n, 32)` | y-axis sample value |
| `z` | `a` (int16_t[32]) | m/s/s | `.db` 展开为 32 列；PyTool 可按基名读 `(n, 32)` | z-axis sample value |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 在 `ArduPilotLog` 导出的 `.db` / `.csv` 中，`x`/`y`/`z` 三个 `int16_t[32]` 数组列会展开为 `x0..x31`、`y0..y31`、`z0..z31`；用 PyTool `LogDBParser` 查询 `'x'` 会自动重组为 `(n, 32)` 矩阵。
- 物理值还原需除以对应 `ISBH.mul`（按 `N` 匹配）。开启 `INS_LOG_BAT_MASK` 才会记录此表；高采样率下可能增大写卡负担（留意 `DSF.Dp` 与 `PM.MaxT`）。
<!-- MANUAL-NOTES:END -->
