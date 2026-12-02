# ISBH · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `ISBH`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `ISBH`，不会再按第 2 列拆分。
- **源码说明**: InertialSensor Batch Logging Header
- **所属专题**: [02 · IMU/振动/FFT/陷波滤波](../topics/02_imu_vibe_fft.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `N` | `H` (uint16_t) | - | - | batch sequence number |
| `type` | `B` (uint8_t) | - | - | indicates if this is accel or gyro data |
| `instance` | `B` (uint8_t) | - | - | IMU sensor instance |
| `mul` | `H` (uint16_t) | - | - | multiplier to be applied to samples in this batch |
| `smp_cnt` | `H` (uint16_t) | - | - | samples in this batch |
| `SampleUS` | `Q` (uint64_t) | μs | - | timestamp of first sample |
| `smp_rate` | `f` (float) | Hz | - | rate at which samples have been collected |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 虽有 `instance` 字段，但第 2 列是 `N` 且类型列为小写 `type`，因此在 `ArduPilotLog` 中**不拆表**，固定为 `ISBH`。
- `type`：`0=Accel`、`1=Gyro`。与 `ISBD` 通过 `N` 关联，用于高采样率 FFT 共振/陷波滤波器评估（优先使用 PyTool `E08_IMU_BATCH_FFT_DB.py` / `E09_FilterReview.py`，算法口径已按 `doc/04_imubatch_crossval.md` 交叉验证）。
<!-- MANUAL-NOTES:END -->
