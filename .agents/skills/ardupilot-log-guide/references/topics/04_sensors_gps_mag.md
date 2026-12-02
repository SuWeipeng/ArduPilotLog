# 04 · GPS / 磁罗盘 / 气压 / 测距 / 光流 / BCN

> 适用场景：GPS Glitch / RTK 掉固定解、罗盘受电机电流干扰、悬停掉高/窜高、测距仪跳变、光流漂移、UWB 信标（BCN）标定。

## 涉及核心表与分表标识

| 源码表名 | ArduPilotLog 表名形态 | 作用 | 单表文档 |
| :--- | :--- | :--- | :--- |
| `GPS` | **可拆** `GPS0`, `GPS1`, ...（按 `I`） | GNSS 定位状态 `Status`、星数 `NSats`、`HDop`、经纬高、地速 | [GPS.md](../tables/GPS.md) |
| `GPA` | **可拆** `GPA0`, `GPA1`, ...（按 `I`） | GPS 精度估计 `HAcc/VAcc/SAcc`、帧间隔 `Delta`、RTCM 统计 | [GPA.md](../tables/GPA.md) |
| `MAG` | **可拆** `MAG0`, `MAG1`, ...（按 `I`） | 三轴磁场 `MagX/Y/Z`、偏置 `Ofs`、电机干扰补偿 `MO` | [MAG.md](../tables/MAG.md) |
| `BARO` | **可拆** `BARO0`, `BARO1`, ...（按 `I`） | 气压高度 `Alt`、气压 `Press`、温度 `Temp`、爬升率 `CRt` | [BARO.md](../tables/BARO.md) |
| `RFND` | **可拆** `RFND0`, `RFND1`, ...（按 `Instance`） | 测距仪距离 `Dist`、状态 `Stat`、安装朝向 `Orient`、信号质量 | [RFND.md](../tables/RFND.md) |
| `OF` | 固定 `OF`（不拆分） | 光流质量 `Qual`、光流角速率 `flowX/Y` 与机体补偿角速率 `bodyX/Y` | [OF.md](../tables/OF.md) |
| `BCN` | 固定 `BCN`（不拆分） | 信标健康、可见数量 `Cnt`、各锚点距离 `D0..D3`、局部位置 `PosX/Y/Z` | [BCN.md](../tables/BCN.md) |

## 分传感器排查要点

### 1. GNSS（`GPS` + `GPA`）
- **缩放红线**：`.db`/`.csv` 中 `GPS.HDop`、`GPS.Alt`、`GPA.HAcc/VAcc/SAcc/VDop/AEl` 已自动 `/ 100.0`；`GPS.Lat/Lng` 仍为 `int32`（`deg * 1e7`）。
- 健康基准：`Status >= 3`（RTK Fixed 为 `6`）、`NSats >= 8`、`HDop < 2.0`、`HAcc < 1.5 m`、`SAcc < 0.5 m/s`、`Delta` 稳定无大毛刺。

### 2. 磁罗盘（`MAG`）
- 检查磁场模长 `|Mag| = sqrt(MagX² + MagY² + MagZ²)` 是否稳定（常规地域约 `400~600 mGauss`）；若随 `BAT.Curr` 或油门同步波动，说明存在电源/电机磁干扰。
- **区分真干扰与姿态耦合**：优先运行 PyTool `E14_MAG_REVIEW.py`，对照 `doc/02_compass_interference_judgement.md` 与 `doc/03_figure_reading.md`。

### 3. 气压计（`BARO`）
- 多气压计对比 `BARO0.Alt` vs `BARO1.Alt`；若油门拉大时 `BARO.Alt` 反向凹陷或剧烈波动，检查下洗气流/海绵遮挡。

### 4. 测距仪 / 光流 / BCN（`RFND` / `OF` / `BCN`）
- `RFND`：先确认 `Stat == 4 (Good)` 与 `Orient`（对地通常为 `25`），再对照 `XKF5.HAGL`、`CTUN.SAlt`。
- `OF`：对比 `flowX` vs `bodyX`、`flowY` vs `bodyY`，验证光流方向与尺度标定。
- `BCN`：`PosX/PosY` 为 `BCN_ORIENT_YAW` 旋转修正**前**的坐标；检查轨迹与标定用 PyTool `E17_BCN.py` 及 `doc/06_bcn_orient_yaw_calibration.md`。
