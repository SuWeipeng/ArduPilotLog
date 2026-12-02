# FTN2 · 可拆实例表（`FTN20`, `FTN21`, ...｜拆分键: `Id`）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `FTN2`
- **ArduPilotLog 表名规则**: 开启 `table_split` 时，ArduPilotLog 按第 2 列 `Id` 的值拆分为 `FTN20`、`FTN21` 等独立表；关闭 `table_split` 时表名为 `FTN2`。
- **源码说明**: FFT Noise Frequency Peak
- **所属专题**: [02 · IMU/振动/FFT/陷波滤波](../topics/02_imu_vibe_fft.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | microseconds since system startup |
| `Id` | `B` (uint8_t) | instance | - | peak id where 0 is the centre peak, 1 is the lower shoulder and 2 is the upper shoulder |
| `PkX` | `f` (float) | Hz | - | noise frequency of the peak on roll |
| `PkY` | `f` (float) | Hz | - | noise frequency of the peak on pitch |
| `PkZ` | `f` (float) | Hz | - | noise frequency of the peak on yaw |
| `BwX` | `f` (float) | Hz | - | bandwidth of the peak frequency on roll where edges are determined by FFT_ATT_REF |
| `BwY` | `f` (float) | Hz | - | bandwidth of the peak frequency on pitch where edges are determined by FFT_ATT_REF |
| `BwZ` | `f` (float) | Hz | - | bandwidth of the peak frequency on yaw where edges are determined by FFT_ATT_REF |
| `SnX` | `f` (float) | - | - | signal-to-noise ratio on the roll axis |
| `SnY` | `f` (float) | - | - | signal-to-noise ratio on the pitch axis |
| `SnZ` | `f` (float) | - | - | signal-to-noise ratio on the yaw axis |
| `EnX` | `f` (float) | - | - | power spectral density bin energy of the peak on roll |
| `EnY` | `f` (float) | - | - | power spectral density bin energy of the peak on roll |
| `EnZ` | `f` (float) | - | - | power spectral density bin energy of the peak on roll |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 分表注意：`FTN2` 自身带 `2`，按 `Id` 拆分后变成 `FTN20`（主峰）、`FTN21`（下肩峰）、`FTN22`（上肩峰）。
<!-- MANUAL-NOTES:END -->
