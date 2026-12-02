# GPA · 可拆实例表（`GPA0`, `GPA1`, ...｜拆分键: `I`）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `GPA`
- **ArduPilotLog 表名规则**: 开启 `table_split` 时，ArduPilotLog 按第 2 列 `I` 的值拆分为 `GPA0`、`GPA1` 等独立表；关闭 `table_split` 时表名为 `GPA`。
- **源码说明**: GPS accuracy information
- **所属专题**: [04 · GPS/磁罗盘/气压/测距/光流/BCN](../topics/04_sensors_gps_mag.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `I` | `B` (uint8_t) | instance | - | GPS instance number |
| `VDop` | `C` (uint16_t * 100) | - | DB/CSV 已自动 `/100.0`，勿再除 100 | vertical dilution of precision |
| `HAcc` | `C` (uint16_t * 100) | m | DB/CSV 已自动 `/100.0`，勿再除 100 | horizontal position accuracy |
| `VAcc` | `C` (uint16_t * 100) | m | DB/CSV 已自动 `/100.0`，勿再除 100 | vertical position accuracy |
| `SAcc` | `C` (uint16_t * 100) | m/s | DB/CSV 已自动 `/100.0`，勿再除 100 | speed accuracy |
| `YAcc` | `f` (float) | deg | - | yaw accuracy |
| `VV` | `B` (uint8_t) | - | - | true if vertical velocity is available |
| `SMS` | `I` (uint32_t) | ms | - | time since system startup this sample was taken |
| `Delta` | `H` (uint16_t) | ms | - | system time delta between the last two reported positions |
| `AEl` | `e` (int32_t * 100) | m | DB/CSV 已自动 `/100.0`，勿再除 100 | altitude above WGS-84 ellipsoid; INT32_MIN (-2147483648) if unknown |
| `RTCMFU` | `H` (uint16_t) | - | - | RTCM fragments used |
| `RTCMFD` | `H` (uint16_t) | - | - | RTCM fragments discarded |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- `Delta` 正常在 `100~200 ms`（5~10 Hz GPS）；若突然出现 `> 500 ms` 毛刺，提示串口阻塞、DMA 丢包或 GPS 掉线。
- `HAcc < 1.5 m`、`SAcc < 0.5 m/s` 较为理想；RTK 下重点看 `RTCMFU` 是否持续增长及 `Status=6`。
<!-- MANUAL-NOTES:END -->
