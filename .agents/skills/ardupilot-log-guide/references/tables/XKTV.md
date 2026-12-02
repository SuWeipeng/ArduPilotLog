# XKTV · 可拆实例表（`XKTV0`, `XKTV1`, ...｜拆分键: `C`）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `XKTV`
- **ArduPilotLog 表名规则**: 开启 `table_split` 时，ArduPilotLog 按第 2 列 `C` 的值拆分为 `XKTV0`、`XKTV1` 等独立表；关闭 `table_split` 时表名为 `XKTV`。
- **源码说明**: EKF3 Yaw Estimator States
- **所属专题**: [03 · EKF/姿态/导航融合](../topics/03_ekf_nav.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `C` | `B` (uint8_t) | instance | - | EKF3 core this data is for |
| `TVS` | `f` (float) | rad | - | Tilt Error Variance from symbolic equations (rad^2) |
| `TVD` | `f` (float) | rad | - | Tilt Error Variance from difference method (rad^2) |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 评估 EKF 倾斜估计协方差（注意源码注释 unit 写 `rad` 但语义为 `rad^2`）；配合 `XKF4.errRP` 判断姿态估计收敛情况。
<!-- MANUAL-NOTES:END -->
