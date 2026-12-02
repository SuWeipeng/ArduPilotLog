---
name: ardupilot-log-guide
description: >-
  Use this skill whenever analyzing ArduPilot flight logs (.bin, SQLite .db, or CSV)
  via ArduPilotLog or PyTool MCP, or when interpreting ArduCopter DataFlash log tables,
  field names, units, scaling, enums/bitmasks, or split table names (e.g. BARO0, XKF10).
---

# ArduPilotLog / PyTool 日志判读与源码映射指南（Copter）

不要凭记忆猜测 ArduPilot 日志字段、单位、缩放倍率或枚举值。先确认库中实际存在的表，再**按专题读排查动线**、**按表名查精确定义**。

## 1. 标准分析流程

1. **先摸清当前日志有哪些表**：
   - 使用 `ardupilotlog:list_tables`（或 `pytool:inspect_db`），确认 `table_split` 状态及实际表名（不同固件/配置下表集合不同，例如无 GPS 机无 `GPS0`，未开批采样无 `ISBH/ISBD`）。
2. **先读专题手册获取排查动线与跨表关联**：
   - 根据问题域读取对应的 [references/topics/](./references/topics/) 文档（一次拿全因果链、阈值与可复用的 PyTool 脚本）。
3. **再按表名精查字段、单位与枚举**：
   - 直接读取 [references/tables/<基名>.md](./references/tables/INDEX.md)；
   - 若该冷门表尚未生成独立 `.md`，运行实时查询脚本（自动兼容 `BARO0`/`XKF10` 等分表名）：
     `python .agents/skills/ardupilot-log-guide/scripts/lookup_msg.py <表名>`

---

## 2. ArduPilotLog 核心映射规则（必读）

### 规则 A：表名与 `table_split` 映射（依据 `APLDataCache.cpp`）

开启 `table_split` 时，ArduPilotLog 仅在满足以下**精确条件**时才拆表：
- 消息名 **不是** `EV`、`MULT`、`UNIT`；且
- 第 2 列字段名（**区分大小写**）精确属于 `{I, Instance, C, IMU, Type, Id}`。

拆表后库内表名为 `<源码基名><第2列整数值>`。常见易混对照：

| 库内表名示例 | 源码基表名 | 拆分键 | 说明 |
| :--- | :--- | :--- | :--- |
| `BARO0`, `GPS1`, `MAG0`, `IMU0`, `CANS0` | `BARO`, `GPS`, `MAG`, `IMU`, `CANS` | `I` | 标准多实例传感器拆表 |
| `VIBE0`, `VIBE1` | `VIBE` | `IMU` | 振动按 IMU 实例拆表 |
| `ESC0`, `RFND0`, `BCL0` | `ESC`, `RFND`, `BCL` | `Instance` | 执行器/测距/电芯拆表 |
| `XKF10`, `XKF41`, `XKFS0`, `XKT0` | `XKF1`, `XKF4`, `XKFS`, `XKT` | `C` | **末尾 `0/1` 才是核号，前面的 `1/4` 是基表名的一部分** |
| `FTN20`, `FTN21` | `FTN2` | `Id` | `2` 是基表名，末尾 `0/1` 是峰编号 `Id` |
| `ORGN0`, `ORGN1` | `ORGN` | `Type` | `0=ekf_origin`, `1=ahrs_home` |
| `RCI2`, `AHR2`, `FTN1`, `PIDR`, `RCO2` | **不拆分（同名）** | - | **末尾数字是表名本身，不是实例号** |
| `BAT`, `PRX`, `CANH`, `ISBH`, `EV` | **不拆分（同名）** | - | 第 2 列为 `Inst`/`Layer`/`Driver`/`N` 或被排除，**全实例混在一张表内，需按列过滤** |

> 提示：调用 `ardupilotlog:list_tables` 或 `get_table_fields` 时，返回 JSON 中的 `base_name` 字段会直接给出源码基表名；直查 `.db` 时可对照 [references/tables/INDEX.md](./references/tables/INDEX.md)（已逐表标注“可拆/固定”）。

### 规则 B：数值缩放映射（依据 `APLDataCache.cpp`）

- **`c` / `C` / `e` / `E`（如 `XKF1.Roll/Pitch/Yaw`、`GPS.HDop/Alt`、`XKF4.SV/SP/SH/SM`、`BARO.Temp`、`BAT.Temp`）**：ArduPilotLog 解码与导出 `.db`/`.csv` 时**已经除以 `100.0`**，读取后就是物理单位，**严禁再除以 100**。
- **`L`（如 `GPS.Lat/Lng`、`POS.Lat/Lng`、`CMD.Lat/Lng`、`ORGN.Lat/Lng`）**：保持原始 `int32`（`deg * 1e7`），转为度数需 `/ 1e7`。
- **`a`（如 `ISBD.x/y/z`）**：`int16[32]` 在 `.db`/`.csv` 中展开为 `x0..x31`、`y0..y31`、`z0..z31`；用 PyTool `LogDBParser` 按 `'x'` 查询会自动拼回 `(n, 32)` 矩阵，还需除以对应 `ISBH.mul`。

---

## 3. 按问题专题路由（先读专题，再按需查单表）

| 排查专题 | 典型症状 / 分析目标 | 专题文档 |
| :--- | :--- | :--- |
| **01 · 事件/错误/模式/健康** | 炸机时间线、模式切换原因、PreArm/上锁原因、卡顿/丢日志/供电 | [01_events_err_mode.md](./references/topics/01_events_err_mode.md) |
| **02 · IMU/振动/FFT/滤波** | 机体抖动、加计削波、共振峰定位、动态陷波参数检查 | [02_imu_vibe_fft.md](./references/topics/02_imu_vibe_fft.md) |
| **03 · EKF/姿态/导航融合** | 航向甩尾/重置、高度突跳、漂移、EKF 切核与创新比超限 | [03_ekf_nav.md](./references/topics/03_ekf_nav.md) |
| **04 · GPS/罗盘/气压/测距/光流/BCN** | GPS Glitch、磁干扰辨别、下洗气压波动、定高雷达、光流、UWB 标定 | [04_sensors_gps_mag.md](./references/topics/04_sensors_gps_mag.md) |
| **05 · 姿态/角速度/位置 PID** | 震荡、超调、跟踪延迟、悬停油门、电机饱和、L1/MPC 控制 | [05_attitude_rate_pid.md](./references/topics/05_attitude_rate_pid.md) |
| **06 · 电池/遥控/电机/ESC/CAN** | 压降掉电、单路电调转速/温度异常、RC 失控、DroneCAN 掉线/错帧 | [06_power_rc_esc_can.md](./references/topics/06_power_rc_esc_can.md) |
| **07 · 任务/避障/围栏/降落** | Auto 航线、避障刹停、围栏触发、精准降落靶标、着陆检测 | [07_mission_fence_land.md](./references/topics/07_mission_fence_land.md) |

---

## 4. 新增专题与同步源码字典

- **新增研究专题**：在 [references/topics/](./references/topics/) 下新建 `08_xxx.md`，写排查逻辑并直接链接到 `../tables/<MSG>.md` 复用单表定义，不要重复抄字段表。
- **同步 `D:\github\ardupilot` 源码**：当固件新增或修改了 `@LoggerMessage` 时，在工作区终端运行：
  `python .agents/skills/ardupilot-log-guide/scripts/sync_from_ardupilot.py --vehicle Copter`
  脚本会自动刷新 `<!-- AUTO-GENERATED:START/END -->` 区块与 `INDEX.md`，并完整保留每张表底部 `<!-- MANUAL-NOTES:START/END -->` 中的中文经验笔记。
