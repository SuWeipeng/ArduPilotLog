# CANH · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `CANH`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `CANH`，不会再按第 2 列拆分。
- **源码说明**: DroneCAN heartbeat status
- **所属专题**: [06 · 电池/遥控/舵机电机/ESC/CAN](../topics/06_power_rc_esc_can.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `Driver` | `B` (uint8_t) | - | - | Driver index |
| `NodeId` | `B` (uint8_t) | instance | - | Node ID |
| `UpTime` | `I` (uint32_t) | s | - | Time since node startup |
| `Health` | `B` (uint8_t) | - | - | 0:Ok, 1:Warning, 2:Error, 3:Critical |
| `Mode` | `B` (uint8_t) | - | - | 0:Operational, 1:Initialization, 2:Maintenance, 3:Software update, 7:Offline |
| `SubMode` | `B` (uint8_t) | - | - | Expected to be 0 |
| `VendorCode` | `H` (uint16_t) | - | - | vendor specific code. In AP_Periph this is available memory in bytes. |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 第 2 列是 `Driver`（非分表键），所有 DroneCAN 节点心跳混在同一张 `CANH` 表里，查询时按 `NodeId` 过滤。
- 若某节点 `UpTime` 飞行中突然归零重启，或 `Mode` 变成 `7 (Offline)`、`Health >= 2`，说明该外设发生过掉电重启或严重故障。
<!-- MANUAL-NOTES:END -->
