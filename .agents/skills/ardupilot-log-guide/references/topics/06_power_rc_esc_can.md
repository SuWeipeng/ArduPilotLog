# 06 · 电池 / 遥控 / 舵机电机 / ESC / CAN

> 适用场景：空中掉电/压降过大、单电调/电机过热或掉转、遥控失控、PWM 输出异常、DroneCAN 节点掉线或总线错帧。

## 涉及核心表与分表标识

| 源码表名 | ArduPilotLog 表名形态 | 作用 | 单表文档 |
| :--- | :--- | :--- | :--- |
| `BAT` | 固定 `BAT`（**不拆分**，第2列叫 `Inst`） | 电压 `Volt`、静息电压 `VoltR`、电流 `Curr`、内阻 `Res`、电量 | [BAT.md](../tables/BAT.md) |
| `ESC` | **可拆** `ESC0`, `ESC1`, ...（按 `Instance`） | 各路电调转速 `RPM`、电流、电调/电机温度、误码率 `Err` | [ESC.md](../tables/ESC.md) |
| `RCOU` | 固定 `RCOU`（不拆分） | 1~14 通道输出 PWM（`C1..C14`，单位 `us`） | [RCOU.md](../tables/RCOU.md) |
| `RCIN` | 固定 `RCIN`（不拆分） | 1~14 通道遥控输入 PWM（`C1..C14`，单位 `us`） | [RCIN.md](../tables/RCIN.md) |
| `RCI2` | 固定 `RCI2`（不拆分，末尾 `2` 是表名本身） | 15~16 通道输入、MAVLink 覆盖掩码 `OMask`、RC Failsafe 状态位 `Flags` | [RCI2.md](../tables/RCI2.md) |
| `POWR` | 固定 `POWR`（不拆分） | 飞控板 5V 供电 `Vcc`、舵机轨 `VServo`、过流标志 | [POWR.md](../tables/POWR.md) |
| `MCU` | 固定 `MCU`（不拆分） | MCU 电压 `MVolt/MVmin/MVmax` 与温度 `MTemp` | [MCU.md](../tables/MCU.md) |
| `CANS` | **可拆** `CANS0`, `CANS1`, ...（按 `I`） | CAN 总线收发统计与错帧/溢出/超时计数 | [CANS.md](../tables/CANS.md) |
| `CANH` | 固定 `CANH`（不拆分，按 `NodeId` 过滤） | DroneCAN 外设节点心跳、在线状态与 `UpTime` | [CANH.md](../tables/CANH.md) |

## 标准排查动线

1. **动力电源与航电供电**：
   - 查 `BAT`（多块电池按 `Inst` 过滤）：大油门拉升时对比 `Curr` 与 `Volt` 压降；`Temp` 在 `.db`/`.csv` 中已除以 `100.0`。
   - 查 `POWR.Vcc`（常态 `4.8~5.2V`）和 `MCU.MVolt`（常态 `3.3V` 附近），排除 BEC 掉电或外设过流（`POWR.AccFlags & 8/16`）。
2. **执行器与电调遥测**：
   - 查 `RCOU`：观察各通道悬停均值是否严重不对称、是否顶到 `MOT_PWM_MIN/MAX` 上下限。
   - 若带电调遥测（`ESC0..n`）：对比同转速指令下各电调 `RPM`、`Curr`、`Temp`、`MotTemp`（已 `/100.0`）和通信 `Err`。
3. **遥控链路**：
   - `RCI2.Flags` 正常应为 `1 (HAS_VALID_INPUT)`；出现 `2` 或 `4` 表示触发遥控失控保护；`OMask != 0` 说明有伴随计算机/地面站注入覆盖指令。
4. **DroneCAN 总线**：
   - 先看 `CANS0/1` 的错误计数（`Rer`、`Bo`、`Ftx`、`Trej`、`Tto`）是否递增；
   - 再看 `CANH` 按 `NodeId` 检查 `UpTime` 是否归零重启、`Health != 0` 或 `Mode == 7 (Offline)`。

## 关联 PyTool 工具

- `E05_ACTUATOR.py` / `E12_Actuators_12Gong.py` / `A01_heliquad_mix_verify.py`
- `E16_HEALTH_REVIEW.py`（含 `POWR/BAT/CANS/CANH` 体检）
