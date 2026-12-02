# IMU · 可拆实例表（`IMU0`, `IMU1`, ...｜拆分键: `I`）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `IMU`
- **ArduPilotLog 表名规则**: 开启 `table_split` 时，ArduPilotLog 按第 2 列 `I` 的值拆分为 `IMU0`、`IMU1` 等独立表；关闭 `table_split` 时表名为 `IMU`。
- **源码说明**: Inertial Measurement Unit data
- **所属专题**: [02 · IMU/振动/FFT/陷波滤波](../topics/02_imu_vibe_fft.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `I` | `B` (uint8_t) | instance | - | IMU sensor instance number |
| `GyrX` | `f` (float) | rad/s | - | measured rotation rate about X axis |
| `GyrY` | `f` (float) | rad/s | - | measured rotation rate about Y axis |
| `GyrZ` | `f` (float) | rad/s | - | measured rotation rate about Z axis |
| `AccX` | `f` (float) | m/s/s | - | acceleration along X axis |
| `AccY` | `f` (float) | m/s/s | - | acceleration along Y axis |
| `AccZ` | `f` (float) | m/s/s | - | acceleration along Z axis |
| `EG` | `I` (uint32_t) | - | - | gyroscope error count |
| `EA` | `I` (uint32_t) | - | - | accelerometer error count |
| `T` | `f` (float) | degC | - | IMU temperature |
| `GH` | `B` (uint8_t) | - | - | gyroscope health |
| `AH` | `B` (uint8_t) | - | - | accelerometer health |
| `GHz` | `H` (uint16_t) | Hz | - | gyroscope measurement rate |
| `AHz` | `H` (uint16_t) | Hz | - | accelerometer measurement rate |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 注意 `GyrX/Y/Z` 单位是 **`rad/s`**（`RATE` 表是 `deg/s`），对比时注意 `× 57.2958` 换算。
- 健康检查重点：`GH=1`、`AH=1`、`EG/EA` 不应持续递增；`GHz/AHz` 异常跌落通常提示总线丢帧或传感器重置。多颗 IMU 之间对比 `AccZ` 和 `Gyr` 可快速识别单颗 IMU 故障或减震垫偏软。
<!-- MANUAL-NOTES:END -->
