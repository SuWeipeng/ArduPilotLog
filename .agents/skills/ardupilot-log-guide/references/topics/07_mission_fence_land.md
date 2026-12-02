# 07 · 航点任务 / 避障 / 围栏 / 精准降落

> 适用场景：Auto 任务航线偏离或卡住、围栏触发返航、避障雷达误刹车/绕障异常、精准降落对准失败、着陆误判。

## 涉及核心表与分表标识

| 源码表名 | ArduPilotLog 表名形态 | 作用 | 单表文档 |
| :--- | :--- | :--- | :--- |
| `CMD` | 固定 `CMD`（不拆分） | 上传到飞控的航点任务定义（`Lat/Lng` 为 `int32*1e7`） | [CMD.md](../tables/CMD.md) |
| `PRX` | 固定 `PRX`（不拆分，按 `Layer` 过滤） | 滤波后 8 扇区避障距离与最近障碍物角度/距离 | [PRX.md](../tables/PRX.md) |
| `PL` | 固定 `PL`（不拆分） | 精准降落视觉/信标检测状态 `Heal/TAcq`、靶标偏移 `pX/pY` | [PL.md](../tables/PL.md) |
| `LDET` | 固定 `LDET`（不拆分） | 着陆检测详细条件标志位 `Flags` | [LDET.md](../tables/LDET.md) |

> 其余相关表（`MISE` 执行中航点、`FNCE/FENC` 地理围栏、`OABR/OADJ` BendyRuler/Dijkstra 避障路径规划、`CAM/TRIG` 快门触发）可通过 [INDEX.md](../tables/INDEX.md) 或 `lookup_msg.py` 查询。

## 标准排查动线

1. **航点任务（`CMD` + `MISE` + `MODE`）**：
   - 先用 `MODE` 确认切入 `Auto` 的时段，对照 `CMD` 查看航点列表与坐标/高度坐标系 `Frame`。
2. **避障与围栏（`PRX` + `ERR` + `MODE`）**：
   - 若莫名悬停刹停或主动退让，查 `MODE.Rsn`（`14=AVOIDANCE`、`10=FENCE_BREACHED`）与 `ERR`（`9=FAILSAFE_FENCE`），再查 `PRX` 各扇区 `D0..D315`、`CDis` 是否出现传感器噪点误报近距离障碍物。
3. **精准降落与着陆判定（`PL` + `LDET` + `RFND`）**：
   - `PL` 中若 `Heal=1` 但 `TAcq=0`，说明传感器健康但未捕获目标；若 `EKFOutl` 激增，说明靶标坐标跳变或相机朝向/安装参数有误。
   - 着陆不自动停桨或空中误上锁，重点对照 `LDET.Flags` 12 个条件位与 `RFND` 对地高度。
