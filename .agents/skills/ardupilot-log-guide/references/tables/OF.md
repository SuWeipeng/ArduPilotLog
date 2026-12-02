# OF · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `OF`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `OF`，不会再按第 2 列拆分。
- **源码说明**: Optical flow sensor data
- **所属专题**: [04 · GPS/磁罗盘/气压/测距/光流/BCN](../topics/04_sensors_gps_mag.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `Qual` | `B` (uint8_t) | - | - | Estimated sensor data quality |
| `flowX` | `f` (float) | rad/s | - | Sensor flow rate, X-axis |
| `flowY` | `f` (float) | rad/s | - | Sensor flow rate,Y-axis |
| `bodyX` | `f` (float) | rad/s | - | derived rotational velocity, X-axis |
| `bodyY` | `f` (float) | rad/s | - | derived rotational velocity, Y-axis |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 光流标定检查：原地纯打杆翻滚/俯仰时，`flowX` 与 `bodyX`、`flowY` 与 `bodyY` 应波形重合且同号（代表光流角度旋转补偿与 `FLOW_FXSCALER/FYSCALER` 正确）；若反号或幅值差大，需查安装方向 `FLOW_ORIENT_YAW`。
<!-- MANUAL-NOTES:END -->
