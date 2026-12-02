# CMD · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `CMD`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `CMD`，不会再按第 2 列拆分。
- **源码说明**: Uploaded mission command information
- **所属专题**: [07 · 航点任务/避障/围栏/精准降落](../topics/07_mission_fence_land.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `CTot` | `H` (uint16_t) | - | - | Total number of mission commands |
| `CNum` | `H` (uint16_t) | - | - | This command's offset in mission |
| `CId` | `H` (uint16_t) | - | - | Command type |
| `Prm1` | `f` (float) | - | - | Parameter 1 |
| `Prm2` | `f` (float) | - | - | Parameter 2 |
| `Prm3` | `f` (float) | - | - | Parameter 3 |
| `Prm4` | `f` (float) | - | - | Parameter 4 |
| `Lat` | `L` (int32_t latitude/longitude) | deglatitude | 保持 raw `int32` (`deg * 1e7`) | Command latitude |
| `Lng` | `L` (int32_t latitude/longitude) | deglongitude | 保持 raw `int32` (`deg * 1e7`) | Command longitude |
| `Alt` | `f` (float) | m | - | Command altitude |
| `Frame` | `B` (uint8_t) | - | - | Frame used for position |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- `CMD` 是任务上传/加载时的航点定义；实际飞到哪个航点时开始执行需对照 `MISE`。注意 `Lat/Lng` 为 `int32 * 1e7`。
<!-- MANUAL-NOTES:END -->
