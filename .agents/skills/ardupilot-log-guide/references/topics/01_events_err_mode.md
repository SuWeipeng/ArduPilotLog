# 01 · 事件 / 错误 / 模式 / 系统健康

> 适用场景：飞行事故时间线还原、PreArm/上锁原因排查、飞控卡顿/丢日志/掉电排查、全机系统体检。

## 涉及核心表与分表标识

| 源码表名 | ArduPilotLog 表名形态 | 作用 | 单表文档 |
| :--- | :--- | :--- | :--- |
| `EV` | 固定 `EV`（不拆分） | 解锁/上锁/落地/EKF重对齐等离散事件 | [EV.md](../tables/EV.md) |
| `ERR` | 固定 `ERR`（不拆分） | 子系统错误码（Failsafe / EKFCHECK / Crash 等） | [ERR.md](../tables/ERR.md) |
| `MODE` | 固定 `MODE`（不拆分） | 模式切换及切入原因 `Rsn` | [MODE.md](../tables/MODE.md) |
| `ARM` | 固定 `ARM`（不拆分） | 解上锁状态、ArmChecks 位掩码与 Method | [ARM.md](../tables/ARM.md) |
| `MSG` | 固定 `MSG`（不拆分） | 固件文本告警/PreArm 提示/启动横幅 | [MSG.md](../tables/MSG.md) |
| `PARM` | 固定 `PARM`（不拆分） | 全量参数及飞行中改参记录 | [PARM.md](../tables/PARM.md) |
| `PM` | 固定 `PM`（不拆分） | 10s 周期主循环频率、MaxT、Load、内部错误 `InE` | [PM.md](../tables/PM.md) |
| `POWR` | 固定 `POWR`（不拆分） | 飞控板电压 `Vcc`、舵机轨电压 `VServo`、过流标志 | [POWR.md](../tables/POWR.md) |
| `MCU` | 固定 `MCU`（不拆分） | MCU 内部供电 `MVolt` 与芯片温度 `MTemp` | [MCU.md](../tables/MCU.md) |
| `DSF` | 固定 `DSF`（不拆分） | 日志写卡丢帧 `Dp` 与写缓冲余量 `FMn` | [DSF.md](../tables/DSF.md) |
| `ORGN` | **可拆** `ORGN0` (`ekf_origin`), `ORGN1` (`ahrs_home`) | 导航原点与 Home 点坐标 | [ORGN.md](../tables/ORGN.md) |
| `LDET` | 固定 `LDET`（不拆分） | 着陆检测器详细状态位 | [LDET.md](../tables/LDET.md) |

## 标准排查动线

1. **先拉时间线锚点**：查 `EV`（`10=ARMED`、`28=NOT_LANDED`、`18=LAND_COMPLETE`、`11=DISARMED`）、`MODE`（看 `Mode` 与 `Rsn`）、`ARM`（看最后一次上锁 `Method`）、`ERR`、`MSG`。
   - 切模式但飞手没拨杆？看 `MODE.Rsn`（如 `3=RADIO_FAILSAFE`、`4=BATTERY_FAILSAFE`、`6=EKF_FAILSAFE`、`10=FENCE_BREACHED`）。
2. **核查飞控与写卡健康**：
   - `PM`：`LR` 应稳定在设定循环率（如 400 Hz），`MaxT` 偶发 `> 10 ms` 且 `Load` 不高多为 SD 卡阻塞（对照 `DSF.Dp` / `DSF.FMn` 和 `XKT0.IMUMax/EKFMax`）；`ErC > 0` 或 `InE != 0` 查 [PM.md](../tables/PM.md) 位表。
   - `POWR` / `MCU`：`Vcc` 应在 `4.8~5.2 V`，`AccFlags` 不应有 `8/16` 过流位。
3. **核对异常参数**：查 `PARM` 中 `Value != Default`，以及同一参数是否在飞行中发生过修改（多条不同 `TimeUS`）。

## 关联 PyTool 工具与文档

- **规范文档**：`doc/05_log_health.md`（全套系统健康源码判读口径）
- **现成脚本**：
  - `E16_HEALTH_REVIEW.py`（系统健康综合分级体检）
  - `E11_Thread.py`（线程调度阻塞定位）
  - `E13_GAP_SCAN.py`（日志全项扫描）
  - `C01_get_param.py` / `C03_bitmask_params.py`（参数读取与位掩码解码）
