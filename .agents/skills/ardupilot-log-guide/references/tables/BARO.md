# BARO · 可拆实例表（`BARO0`, `BARO1`, ...｜拆分键: `I`）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `BARO`
- **ArduPilotLog 表名规则**: 开启 `table_split` 时，ArduPilotLog 按第 2 列 `I` 的值拆分为 `BARO0`、`BARO1` 等独立表；关闭 `table_split` 时表名为 `BARO`。
- **源码说明**: Gathered Barometer data
- **所属专题**: [04 · GPS/磁罗盘/气压/测距/光流/BCN](../topics/04_sensors_gps_mag.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `I` | `B` (uint8_t) | instance | - | barometer sensor instance number |
| `Alt` | `f` (float) | m | - | calculated altitude |
| `AltAMSL` | `f` (float) | m | - | altitude AMSL |
| `Press` | `f` (float) | Pa | - | measured atmospheric pressure |
| `Temp` | `c` (int16_t * 100) | degC | DB/CSV 已自动 `/100.0`，勿再除 100 | measured atmospheric temperature |
| `CRt` | `f` (float) | m/s | - | derived climb rate from primary barometer |
| `SMS` | `I` (uint32_t) | ms | - | time last sample was taken |
| `Offset` | `f` (float) | m | - | raw adjustment of barometer altitude, zeroed on calibration, possibly set by GCS |
| `GndTemp` | `f` (float) | degC | - | temperature on ground, specified by parameter or measured while on ground |
| `H` | `B` (uint8_t) | - | - | true if barometer is considered healthy |
| `CPress` | `f` (float) | Pa | - | compensated atmospheric pressure |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 若起飞/悬停时高度上下窜动，对比 `BARO0.Alt` vs `CTUN.Alt` vs `-XKF10.PD`：若 `BARO.Alt` 随油门/迎风骤降或抖动，多为**旋翼下洗气流吹到气压孔（需加海绵/防风罩）**；多气压计时对比 `BARO0` 与 `BARO1` 可定位单颗损坏。
<!-- MANUAL-NOTES:END -->
