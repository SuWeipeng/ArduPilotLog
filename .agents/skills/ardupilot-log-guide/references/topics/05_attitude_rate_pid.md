# 05 · 姿态 / 角速度 / 位置 PID 控制

> 适用场景：飞行震荡、发飘、响应迟钝、定高掉高/抽搐、位置环超调、电机饱和、L1 自适应 / MPC 控制器效果评估。

## 涉及核心表与分表标识

| 源码表名 | ArduPilotLog 表名形态 | 作用 | 单表文档 |
| :--- | :--- | :--- | :--- |
| `ATT` | 固定 `ATT`（不拆分） | 外环姿态跟踪：`DesRoll/Roll`、`DesPitch/Pitch`、`DesYaw/Yaw` | [ATT.md](../tables/ATT.md) |
| `RATE` | 固定 `RATE`（不拆分） | 内环角速度与垂向加速度跟踪及归一化输出 | [RATE.md](../tables/RATE.md) |
| `PIDR` / `PIDP` / `PIDY` | 固定同名（不拆分） | Roll / Pitch / Yaw 角速度 PID 分项（`P/I/D/FF/Dmod/Flags`） | [PIDR.md](../tables/PIDR.md) · [PIDP.md](../tables/PIDP.md) · [PIDY.md](../tables/PIDY.md) |
| `PIDA` / `PIDN` / `PIDE` | 固定同名（不拆分） | 垂向加速度 / 北向速度 / 东向速度 PID 分项 | [PIDA.md](../tables/PIDA.md) · [PIDN.md](../tables/PIDN.md) · [PIDE.md](../tables/PIDE.md) |
| `PSCD` / `PSCN` / `PSCE` | 固定同名（不拆分） | D / N / E 三轴位置-速度-加速度（`D*` 期望 / `T*` 整形目标 / 实测） | [PSCD.md](../tables/PSCD.md) · [PSCN.md](../tables/PSCN.md) · [PSCE.md](../tables/PSCE.md) |
| `CTUN` | 固定 `CTUN`（不拆分） | 油门输入/输出/悬停油门 `ThI/ThO/ThH`、定高跟踪 `DAlt/Alt/BAlt/SAlt` | [CTUN.md](../tables/CTUN.md) |
| `MOTB` | 固定 `MOTB`（不拆分） | 混控余量、电池电压补偿与电机平衡标志 `FailFlags` | [MOTB.md](../tables/MOTB.md) |
| `L1C` / `L1F` | 固定同名（不拆分） | 本地扩展 L1 自适应增强日志（扰动估计、修正输出、预测误差） | [L1C.md](../tables/L1C.md) · [L1F.md](../tables/L1F.md) |

## 从外到内逐环排查动线

1. **先看是不是执行器饱和（`MOTB` + `PID*.Flags` + `RCOU`）**：
   - `MOTB.FailFlags` 常态应为 `2`；若 `ThrOut >= ThrAvMx` 或 `PID*.Flags & 1 (LIMIT)` 频繁置位，说明控制量打满饱和（推重比不足、重心偏或电机故障），此时调大 PID 只会恶化。
2. **再看内环角速度（`RATE` + `PIDR/PIDP/PIDY`）**：
   - 对比 `Tar` vs `Act`：相位大幅滞后说明 `P/FF` 偏小或滤波延迟大；高频锯齿震荡看 `D` 项是否毛刺过大、`Dmod < 1` 是否频繁介入。
   - 检查 `I` 项是否长期单边偏置（常见原因：重心偏、电机安装歪、桨叶不平衡）。
3. **再看姿态环与位置/定高外环（`ATT` + `CTUN` + `PSCD/PSCN/PSCE` + `PIDA/PIDN/PIDE`）**：
   - 若 `ATT` 跟踪很好但悬停位置仍漂，问题往往在 **EKF 定位漂移** 或 **外环位置/速度增益（`PSCN/E`, `PIDN/E`）**，而非内环姿态。
   - 若 `CTUN.ThH > 0.65`，提示载重偏高动力余量不足；对比 `DAlt/Alt/BAlt` 定位定高问题。

## 关联 PyTool 工具

- **经典 PID / 执行器**：`E01_RAT_PID_RP.py`、`E02_PID_REVIEW.py`、`E03_RAT_PID_Y.py`、`E04_ANG_P_PR.py`、`E06_ANG_P_Y.py`、`E07_ALT_HOLD_PID.py`、`E10_LOITER_PID.py`、`E05_ACTUATOR.py`、`E12_Actuators_12Gong.py`
- **定制 L1 / MPC / 混控复算**：`A01_heliquad_mix_verify.py`、`A03_L1_ACC_IDENTIFY.py`、`A04_L1_EFFECT_REVIEW.py`、`A05_MPC_Z_IDENTIFY.py`、`A06_MPC_NE_REVIEW.py`、`A07_L1_MAXOUT_BUDGET.py`
