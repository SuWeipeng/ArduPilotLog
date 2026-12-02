# FTN1 · 固定表名（不拆分（末尾数字是表名本身，不是实例号））

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `FTN1`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `FTN1`，不会再按第 2 列拆分。
- **源码说明**: FFT Filter Tuning
- **所属专题**: [02 · IMU/振动/FFT/陷波滤波](../topics/02_imu_vibe_fft.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | microseconds since system startup |
| `PkAvg` | `f` (float) | Hz | - | peak noise frequency as an energy-weighted average of roll and pitch peak frequencies |
| `BwAvg` | `f` (float) | Hz | - | bandwidth of weighted peak frequency where edges are determined by FFT_ATT_REF |
| `SnX` | `f` (float) | - | - | signal-to-noise ratio on the roll axis |
| `SnY` | `f` (float) | - | - | signal-to-noise ratio on the pitch axis |
| `SnZ` | `f` (float) | - | - | signal-to-noise ratio on the yaw axis |
| `FtX` | `f` (float) | % | - | harmonic fit on roll of the highest noise peak to the second highest noise peak |
| `FtY` | `f` (float) | % | - | harmonic fit on pitch of the highest noise peak to the second highest noise peak |
| `FtZ` | `f` (float) | % | - | harmonic fit on yaw of the highest noise peak to the second highest noise peak |
| `FHX` | `B` (uint8_t) | - | - | FFT health, X-axis |
| `FHY` | `B` (uint8_t) | - | - | FFT health, Y-axis |
| `FHZ` | `B` (uint8_t) | - | - | FFT health, Z-axis |
| `Tc` | `I` (uint32_t) | μs | - | FFT cycle time |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 注意 `FTN1` 末尾的 `1` 是表名一部分（不拆表）；开启机载实时 FFT（`FFT_ENABLE=1`）时才会记录，`PkAvg`/`BwAvg` 可用于验证动态陷波中心频率与带宽跟踪是否正常。
<!-- MANUAL-NOTES:END -->
