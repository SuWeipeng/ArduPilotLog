# PM · 固定表名（不拆分）

<!-- AUTO-GENERATED:START -->
- **ArduPilot 源码消息名**: `PM`
- **ArduPilotLog 表名规则**: 无论是否开启 `table_split`，表名均固定为 `PM`，不会再按第 2 列拆分。
- **源码说明**: autopilot system performance and general data dumping ground
- **所属专题**: [01 · 事件/错误/模式/系统健康](../topics/01_events_err_mode.md)

## 字段定义（来自 ArduPilot 源码）

| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |
| :--- | :--- | :--- | :--- | :--- |
| `TimeUS` | `Q` (uint64_t) | μs | - | Time since system startup |
| `LR` | `H` (uint16_t) | Hz | - | Main loop rate |
| `NLon` | `H` (uint16_t) | - | - | Number of long loops detected |
| `NL` | `H` (uint16_t) | - | - | Number of measurement loops for this message |
| `MaxT` | `I` (uint32_t) | - | - | Maximum loop time |
| `Mem` | `I` (uint32_t) | B | - | Free memory available |
| `Load` | `H` (uint16_t) | d% | - | System processor load |
| `ErrL` | `H` (uint16_t) | - | - | Internal error line number; last line number on which a internal error was detected |
| `InE` | `I` (uint32_t) | - | - | Internal error mask; which internal errors have been detected `[Bitmask: AP_InternalError::error_t]` |
| `ErC` | `I` (uint32_t) | - | - | Internal error count; how many internal errors have been detected |
| `SPIC` | `I` (uint32_t) | - | - | Number of SPI transactions processed |
| `I2CC` | `I` (uint32_t) | - | - | Number of i2c transactions processed |
| `I2CI` | `I` (uint32_t) | - | - | Number of i2c interrupts serviced |
| `Ex` | `I` (uint32_t) | μs | - | number of microseconds being added to each loop to address scheduler overruns |
| `R` | `Q` (uint64_t) | μs | - | RTC time, time since Unix epoch |

## 枚举与位掩码定义

### `InE` (Bitmask: `AP_InternalError::error_t`)

| 值 | 名称 | 说明 |
| :--- | :--- | :--- |
| `1` | `logger_mapfailure` |  |
| `2` | `logger_missing_logstructure` |  |
| `4` | `logger_logwrite_missingfmt` |  |
| `8` | `logger_too_many_deletions` |  |
| `16` | `logger_bad_getfilename` |  |
| `32` | `panic` |  |
| `64` | `logger_flushing_without_sem` |  |
| `128` | `logger_bad_current_block` |  |
| `256` | `logger_blockcount_mismatch` |  |
| `512` | `logger_dequeue_failure` |  |
| `1024` | `constraining_nan` |  |
| `2048` | `watchdog_reset` |  |
| `4096` | `iomcu_reset` |  |
| `8192` | `iomcu_fail` |  |
| `16384` | `spi_fail` |  |
| `32768` | `main_loop_stuck` |  |
| `65536` | `gcs_bad_missionprotocol_link` |  |
| `131072` | `bitmask_range` |  |
| `262144` | `gcs_offset` |  |
| `524288` | `i2c_isr` |  |
| `1048576` | `flow_of_control` |  |
| `2097152` | `switch_full_sector_recursion` |  |
| `4194304` | `bad_rotation` |  |
| `8388608` | `stack_overflow` |  |
| `16777216` | `imu_reset` |  |
| `33554432` | `gpio_isr` |  |
| `67108864` | `mem_guard` |  |
| `134217728` | `dma_fail` |  |
| `268435456` | `params_restored` |  |
| `536870912` | `invalid_arg_or_result` |  |
| `1073741824` | `__LAST__` |  |

<!-- AUTO-GENERATED:END -->

<!-- MANUAL-NOTES:START -->
## 中文判读要点与补充笔记

- 每 10s 记录一次，代表过去 10s 主循环健康报告（详细源码口径见 PyTool `doc/05_log_health.md`）。
- 400 Hz 飞控常态：`LR≈400`、`NLon=0`、`MaxT < 3000 µs`、`Load` 约 `300~500‰`（注意 `Load` 在源码里单位是 `‰`，即 1000=100%；若 `LR < 95%` 配置值则 `Load` 会被置为满载 `1000`）。
- 若 `Load` 不高但 `MaxT` 偶发冲高到 `>10000 µs`，多为阻塞型卡顿（如 SD 卡写入），可配合 `XKT`/`E11_Thread.py` 定位；若 `ErC > 0` 或 `InE != 0`，说明触发过固件级内部错误。
<!-- MANUAL-NOTES:END -->
