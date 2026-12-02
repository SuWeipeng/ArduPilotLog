# VIBE · 可拆实例表（`VIBE0`, `VIBE1`, ...｜拆分键: `IMU`）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `VIBE`
- **ArduPilotLog 表名规则**: 开启 `table_split` 时，ArduPilotLog 按第 2 列 `IMU` 的值拆分为 `VIBE0`、`VIBE1` 等独立表；关闭 `table_split` 时表名为 `VIBE`。
- **源码说明**: Processed (acceleration) vibration information
- **所属专题**: [02 · IMU/振动/FFT/陷波滤波](../topics/02_imu_vibe_fft.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `IMU` | `B` (uint8_t) | instance | - | Vibration instance number |
| `VibeX` | `f` (float) | m/s/s | - | Filtered accelerometer vibration, x-axis |
| `VibeY` | `f` (float) | m/s/s | - | Filtered accelerometer vibration, y-axis |
| `VibeZ` | `f` (float) | m/s/s | - | Filtered accelerometer vibration, z-axis |
| `Clip` | `I` (uint32_t) | - | - | Number of clipping events on this accelerometer |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- `VibeX/Y/Z` 是高通滤波后的加速度计振动标准差估计（单位 `m/s/s`）：一般 `< 15 m/s/s` 良好，`15~30` 偏高，`> 30` 危险（易导致 EKF 高度/位置发散）；`Clip` 理想应全程为 `0` 增量。
- **时域相关性判读**：用 PyTool `E15_VIBE_REVIEW.py` 并结合 `doc/01_vibe_corr_reading.md`；**频域共振定位**：需看 `ISBH`/`ISBD`（`E07/E08/E09`）。
<!-- MANUAL-NOTES:END -->
