# 02 · IMU / 振动 / FFT / 陷波滤波

> 适用场景：飞行抖动、电机发热、PID 无法拉高、EKF 高度/位置发散、陷波滤波器参数标定。

## 涉及核心表与分表标识

| 源码表名 | ArduPilotLog 表名形态 | 作用 | 单表文档 |
| :--- | :--- | :--- | :--- |
| `VIBE` | **可拆** `VIBE0`, `VIBE1`, ...（按 `IMU`） | 高通滤波后三轴振动水平与削波次数 `Clip` | [VIBE.md](../tables/VIBE.md) |
| `IMU` | **可拆** `IMU0`, `IMU1`, ...（按 `I`） | 原始陀螺 (`rad/s`) / 加计 (`m/s/s`)、温度、采样率与错帧 | [IMU.md](../tables/IMU.md) |
| `ISBH` | 固定 `ISBH`（不拆分） | IMU 批采样头（批次号 `N`、传感器 `type/instance`、倍率 `mul`、采样率） | [ISBH.md](../tables/ISBH.md) |
| `ISBD` | 固定 `ISBD`（不拆分） | IMU 批采样 32 点数组数据（`.db` 展开为 `x0..x31` 等） | [ISBD.md](../tables/ISBD.md) |
| `FTN1` | 固定 `FTN1`（不拆分，末尾 `1` 是表名本身） | 机载实时 FFT 主峰频率 `PkAvg`、带宽、信噪比 | [FTN1.md](../tables/FTN1.md) |
| `FTN2` | **可拆** `FTN20`, `FTN21`, ...（按 `Id`） | 机载 FFT 各峰中心频率（0=主峰，1/2=肩峰） | [FTN2.md](../tables/FTN2.md) |

> 冷门表（`ACC`、`GYR`、`FTN`、`FTN3`、`FTNS`、`FCN`、`FCNS`）可通过 `INDEX.md` 或 `lookup_msg.py` 查询。

## 标准排查动线

1. **先看时域振动总览（`VIBE0/1/...`）**：
   - `VibeX/Y/Z`：`< 15 m/s/s` 良好；`15~30 m/s/s` 偏高；`> 30 m/s/s` 危险，极易引发 Z 轴高度漂移或姿态发散。
   - `Clip`：飞行全程增量应为 `0`。一旦 `Clip` 增长，说明加速度计量程饱和，伴随严重高度估算失真。
   - 若多颗 IMU（`VIBE0` vs `VIBE1`）差异巨大，检查对应 IMU 安装/减震/芯片故障。
2. **再看原始 IMU 健康（`IMU0/1/...`）**：
   - 检查 `GH=1`、`AH=1`，以及 `EG/EA`（错误计数）是否上涨、`GHz/AHz` 是否掉帧。
   - 注意 `IMU.GyrX/Y/Z` 单位为 **`rad/s`**，而 `RATE` 为 **`deg/s`**。
3. **定位共振频率与评估陷波滤波（`ISBH` + `ISBD` / `FTN1` / `FTN2`）**：
   - 先用 `inspect_db` 确认 `ISBH`/`ISBD` 是否存在（需固件开启 `INS_LOG_BAT_MASK`）。
   - 用 FFT 找出高频共振峰（如桨叶基频/倍频），判断 `INS_HNTCH_*` / `INS_NOTCH_*` 陷波前后的衰减效果。

## 关联 PyTool 工具与文档

- **规范文档**：
  - `doc/01_vibe_corr_reading.md`（VIBE 时域相关性读数五步法）
  - `doc/03_figure_reading.md`（E15 振动图面板读法）
  - `doc/04_imubatch_crossval.md`（ISBH/ISBD 算法与口径交叉验证）
- **现成脚本**：
  - `E15_VIBE_REVIEW.py`（振动时域分析）
  - `E08_IMU_BATCH_FFT_DB.py` / `E07_IMU_BATCH_FFT.py`（ISBH/ISBD 共振谱与陷波建议）
  - `E09_FilterReview.py` / `E09B_FilterReview_BIN.py`（滤波器前后对比）
