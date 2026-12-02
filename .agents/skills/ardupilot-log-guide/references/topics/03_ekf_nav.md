# 03 · EKF / 姿态 / 导航融合

> 适用场景：飞行中漂移、甩尾/航向跳变、高度突跳、EKF Failsafe、主备 EKF 核心切换（`ERR Subsys=24`）。

## 涉及核心表与分表标识

| 源码表名 | ArduPilotLog 表名形态 | 作用 | 单表文档 |
| :--- | :--- | :--- | :--- |
| `XKF1` | **可拆** `XKF10`, `XKF11`, ...（按 `C`） | EKF3 主状态：姿态、速度 `VN/VE/VD`、位置 `PN/PE/PD`、陀螺零偏 | [XKF1.md](../tables/XKF1.md) |
| `XKF2` | **可拆** `XKF20`, `XKF21`, ...（按 `C`） | 加计零偏 `AX/AY/AZ`、风速估计、磁场估计 `MN/ME/MD` & `MX/MY/MZ` | [XKF2.md](../tables/XKF2.md) |
| `XKF3` | **可拆** `XKF30`, `XKF31`, ...（按 `C`） | 带单位的原始创新量（速度/位置/磁场/航向）与错误评分 `ErSc` | [XKF3.md](../tables/XKF3.md) |
| `XKF4` | **可拆** `XKF40`, `XKF41`, ...（按 `C`） | **最关键健康表**：归一化创新比 `SV/SP/SH/SM`、状态位 `SS`、超时 `TS`、主核 `PI` | [XKF4.md](../tables/XKF4.md) |
| `XKF5` | **可拆** `XKF50`, `XKF51`, ...（按 `C`） | 光流/测距融合创新、`HAGL` 与气压偏移 `BOf` | [XKF5.md](../tables/XKF5.md) |
| `XKFS` | **可拆** `XKFS0`, `XKFS1`, ...（按 `C`） | 当前选用的传感器索引（`MI/BI/GI/AI`）、融合源集 `SS` 与 `MAG_FUSION` | [XKFS.md](../tables/XKFS.md) |
| `XKT` | **可拆** `XKT0`, `XKT1`, ...（按 `C`） | EKF 积分步长与调度计时 | [XKT.md](../tables/XKT.md) |
| `XKTV` | **可拆** `XKTV0`, `XKTV1`, ...（按 `C`） | 倾斜角估计方差 `TVS/TVD` | [XKTV.md](../tables/XKTV.md) |
| `ATT` | 固定 `ATT`（不拆分） | 对外输出的规范姿态与期望姿态 | [ATT.md](../tables/ATT.md) |
| `AHR2` | 固定 `AHR2`（不拆分，末尾 `2` 是表名本身） | 备用 DCM 姿态与位置输出（用于交叉对比） | [AHR2.md](../tables/AHR2.md) |
| `POS` | 固定 `POS`（不拆分） | 对外输出的规范位置（`Lat/Lng` 为 `int32*1e7`） | [POS.md](../tables/POS.md) |

> 分表防呆：`XKF1`~`XKF5` 自身就带数字，开启 `table_split` 后会变成 `XKF10`/`XKF11`、`XKF40`/`XKF41`；**末尾的 `0/1` 才是 EKF 核编号 `C`**。

## 标准排查动线

1. **先看创新测试比与标志位（`XKF40` / `XKF41`）**：
   - `SV`（速度）、`SP`（位置）、`SH`（高度）、`SM`（磁力计）：常态应 `< 0.5`；**`>= 1.0` 表示该传感器测量被 EKF 拒绝**。
   - 检查 `FS`（NaN/故障位）、`TS`（超时位）、`SS`（是否出现 `16384=GPS_GLITCHING` 或 `262144=DEAD_RECKONING`）、`PI`（是否切过主核）、`OFN/OFE`（是否发生位置重置）。
2. **定位哪类观测量出了问题**：
   - 若 `SM` 高 / 发生 `EV.Id=62 (EKF_YAW_RESET)` → 查 `XKF3.IMX/IMY/IMZ/IYAW` + `XKFS.MAG_FUSION` + [04 · 传感器专题](./04_sensors_gps_mag.md) 的 `MAG` 与罗盘分析。
   - 若 `SH` 高 / 高度突跳 → 查 `XKF3.IPD` + `XKF5.BOf` + `BARO`/`RFND` + `VIBE.Clip`。
   - 若 `SV`/`SP` 高 → 查 `XKF3.IVN/IVE/IPN/IPE` + `GPS`/`GPA`/`BCN`/`OF`。
3. **多核与备用姿态交叉对比**：
   - 对比 `XKF10` vs `XKF11`（以及 `ATT` vs `AHR2`）：若某核姿态/速度单独漂移，结合 `XKF3.ErSc` 和对应 `IMU0/1` 排查硬件传感器或振动。

## 关联 PyTool 工具与文档

- **现成脚本**：`A02_ekf_review.py`（EKF3 综合体检）、`E14_MAG_REVIEW.py`（罗盘与航向创新分析）、`E16_HEALTH_REVIEW.py`
