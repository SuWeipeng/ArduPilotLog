# ArduPilotLog 中文说明

> **文档导航**
> - **[English README (ReadMe.md)](ReadMe.md)**
> - **[项目初始功能（旧版 README 归档）](doc/README_Initial.md)**
> - **[设置文件与界面功能详细参考](README_设置与功能说明.md)**

**ArduPilotLog** 是一款面向 **ArduPilot** 飞控 DataFlash 二进制日志（`*.bin` / `*.BIN`）及 CSV 日志目录的轻量级快速绘图与数据转换工具，基于 **Qt 6（Widgets + QML）**、**QCustomPlot** 与 **SQLite** 开发。

设计目标：快速打开日志、流畅绘图排障、按时间窗裁剪、按传感器实例拆表、用 `.conf` / Python 脚本沉淀调试经验，并无损转换为 **SQLite（`.db`）** 或 **CSV** 供 Python / MATLAB / Excel / SQLite 工具做深度分析。

---

## 核心能力与数据流

```text
*.bin / *.csv
   │
   ▼  （后台线程 APLReadWorker 解码，不阻塞界面）
APLDataCache（内存二进制行缓存，支持 Split Table 拆表 / 白黑名单过滤 / Trim 时间裁剪）
   ├──► 点选绘图（左侧消息树勾选 → QCustomPlot 实时绘图）
   ├──► 数据分析窗（Data Analyze 10 通道精调：Scale / X+ / Y+ / 线型 / 颜色）
   ├──► .conf 绘图脚本（一键复现经验曲线 + 水平参考线）
   ├──► 导出 *.db（SQLite 数据库：maintable + 各消息子表）
   ├──► 导出 *.csv（<日志名>_csv/*.csv + metadata.json）
   ├──► 生成并运行 Python 脚本（PyTool/ + utilities/LogDBParser & LogCSVParser）
   └──► 系统托盘常驻 + 内置本地 MCP Server（127.0.0.1:28765/mcp 与 --mcp-bridge）
```

---

## 使用指南

### 1. 打开日志（`File → Open ArduPilotLog`）

- 程序启动时会自动弹出打开文件对话框，初始目录读取 `settings.json` 中的 `opendir`（不存在时回退到桌面）；点击**取消**不会清空当前已加载的日志和图线。
- **二进制模式（`*.bin` / `*.BIN`）**：在后台线程解码并显示进度条；X 轴自动识别 `TimeUS`（微秒）或 `TimeMS`（毫秒），时长小于 1 小时显示 `Time (Min:S.MS)`，大于等于 1 小时自动切换为 `Time (H:Min:S.MS)`。
- **CSV 模式（`*.csv` / `*.CSV`）**：选中目录中任意一个 `.csv` 文件后，会自动扫描该目录下全部 `*.csv` 表头建立消息树；此时导出/裁剪/拆表菜单自动隐藏，并自动勾选 `Python Ignore *.db`。

---

### 2. 三种绘图方式

#### 方式一：点选绘图（快速定位问题）
1. 在左侧消息树中展开消息类型，勾选字段即可立即绘图。
2. **视角与颜色保持**：
   - 在已缩放查看局部异常片段时，再勾选新曲线会**保持当前 X 轴缩放窗口**，仅自适应 Y 轴。
   - 取消勾选某条曲线时只精准移除该曲线，不会重绘其余曲线，也不改变其他曲线的颜色。
3. **画布交互**：
   - **左键拖动**平移、**滚轮**缩放、**单击**选中曲线。
   - **右键菜单**：
     - `Clear` —— 清空全部曲线并取消树勾选；
     - `Reset graph` —— 复位 X/Y 轴范围至全览；
     - `zoom X` / `zoom Y` / `Zoom All` —— 仅缩放 X 轴、仅缩放 Y 轴或恢复双向缩放。
4. **按实例拆表（`Tools → Split Table`）**：
   - 对第 2 列为实例标识（`I`、`Instance`、`C`、`IMU`、`Type`、`Id`，排除 `EV`/`MULT`/`UNIT`）的多实例消息，勾选 **Split Table** 后会按实例号拆分为独立子表（如 `BARO` → `BARO0`、`BARO1`；`IMU` → `IMU0`、`IMU1`）。
   - 左侧消息树按 **原始消息名 → 实例号 → 字段** 三层分组展示；图例、DB/CSV 导出和 Python 脚本均使用真实表名（如 `BARO0.Alt`）。

#### 方式二：数据分析窗（`Tools → Data Analyze`）
QML 实现的 10 通道精确对比面板，适合锁定少量关键信号后调整量纲与相位：

| 列名 | 作用说明 |
|---|---|
| **State** | 开关该通道显隐（显示 `1`~`10` 表示开启，`hide` 表示隐藏）。 |
| **Table / Field** | 选择真实表名（开启 Split Table 时显示如 `BARO0`、`BARO1`）与字段名。 |
| **Scale** | 纵轴缩放系数（`y = (原始值 + Y+) × Scale`），支持 **6 位有效数字**（如角度转弧度 `0.017453`）。 |
| **X+ / Y+** | X 轴原始时间偏移与 Y 轴平移，用于相位对齐或上下错开对比。 |
| **Line** | 10 种线型/标记（`Normal`、`Line1`~`Line3`、`Dot1`~`Dot3`、`Mark1`~`Mark3`）。 |
| **Color** | 10 种预置颜色，已启用的颜色会自动从其他行下拉列表中去重。 |

- 修改 `Scale` / `X+` / `Y+` 后，按**回车**或**点击其他区域失焦**都会自动生效。
- 底部提供 **`Init`**（复位全部通道）和 **`Hide All`**（一键隐藏全部通道）。

#### 方式三：`.conf` 绘图脚本（`File → Load *.conf`）
用纯文本 `.conf` 文件固化排查经验，仓库 [`conf/`](conf/) 内置 32 个 ArduPilot 常用脚本示例：

```text
# '#' 开头的行为注释（空行及前后空白自动忽略）

# 1. 基础曲线：表名.字段名.线型.颜色
ATT.DesRoll.0.0
ATT.Roll.0.2

# 2. 带缩放与平移：表名.字段名.线型.颜色(Scale, OffsetX, OffsetY)
ATT.DesYaw.0.0(0.01745329252, 0, 0)
IMU.AccX.0.1(0.2, 0, 101070)

# 3. 水平参考线：<const> 表名:数值 线型.颜色  （也可简写为 <> 表名:数值 线型.颜色）
<const> BARO:200 0.0
<> PIDY:0.465421133865 0.6
```

- **LineStyle（`0`~`9`）**：`0` 正常 · `1` 加粗(2px) · `2` 加阴影 · `3` 加粗+阴影 · `4` 虚线 · `5` 粗点线 · `6` 点划线+阴影 · `7` 线+空心圆 · `8` 线+实心圆 · `9` 仅空心圆
- **Color（`0`~`9`）**：`0` 红 · `1` 绿 · `2` 蓝 · `3` 紫 · `4` 棕 · `5` 粉 · `6` 深天蓝 · `7` 橙 · `8` 深青 · `9` 金
- 脚本目录会优先读取 `<日志目录>/conf/`，否则记住上次使用的目录（存于 `confdir.txt`）。

---

### 3. 时间游标（`Show TimeUS`）与时间窗裁剪（`Trim`）

1. 勾选 **`Tools → Show TimeUS`**：鼠标在绘图区移动时显示红色虚线游标，顶部实时显示原始时间戳（自动区分 `TimeUS` 的 `us` 和 `TimeMS` 的 `ms`）。
2. 在图上**左键点击两个位置**放置两条固定红色虚线（自动保留最近两次点击）：
   - 两条标线齐备后，第 2 条标线自动附带显示区间时长 **`(Δt: X.XXX s)`**，并将自动排序后的起止时间设为 `trim_from` / `trim_to`。
3. 点击 **`File → Trim`**：将时间窗写入 `settings.json` 并重新解码日志，仅保留 `[trim_from, trim_to]` 内的数据。
   - 参数与元数据消息（`PARM`、`FMTU`、`UNIT`、`MULT`）会**自动豁免并保留**，不受起始时间裁剪影响。
4. 裁剪后再导出 `.db` / `.csv`，文件名会自动附加 `_trim` 后缀。
5. **取消裁剪**：关闭 `Show TimeUS`（或右键 `Clear` 清除标线）后再次点击 **`File → Trim`**，即可清零 `trim_from`/`trim_to` 恢复完整日志。

---

### 4. 数据导出与 Python / MATLAB 联动

#### 导出 SQLite 数据库（`File → Export *.db`）
- 在后台线程将当前缓存的所有表写入单个 `.db` 文件（默认命名 `<日志名>[_<过滤文件名>-<mode>][_trim].db`），并通过主窗口进度条反馈进度。
- 数据库包含 `maintable`（消息格式定义总表）以及按消息名生成的独立数据表（含 `LineNo INTEGER PRIMARY KEY`）。

#### 导出 CSV（`File → Export *.csv`）
- 在日志同目录生成 `<日志名>_csv/` 文件夹，包含每类消息一个 `<消息名>.csv` 和一份 `metadata.json`。
- 也可在 `settings.json` 中设置 `"save_csv": true`，实现打开 `.bin` 时自动导出 CSV。
- 文本字段若包含逗号、引号或换行（如 `MSG.Message`），会自动按标准 CSV 引号规则转义，防止列错位。

#### Python 分析脚本工作流（`Generate .py` 与 `Load *.py`）
1. 先在 `settings.json` 中配置有效的 `"python_path"`（如 `"C:/ProgramData/anaconda3/python.exe"`）。
2. 在左侧消息树中勾选需要分析的字段。
3. 点击 **`File → Generate .py for DB`** 或 **`File → Generate .py for CSV`**：
   - 自动在日志目录下创建 `PyTool/` 和 `PyTool/utilities/`（内置 `LogDBParser.py`、`LogCSVParser.py`、`MathCommon.py`、`utilities.py` 及示例脚本）。
   - 在 `PyTool/` 中生成 `generated_for_db.py` 或 `generated_for_csv.py`（每张表只读取一次并自动生成对应 Python 变量）。
4. 按需编辑脚本加入 matplotlib / numpy 绘图或滤波逻辑后，通过 **`File → Load *.py`** 直接运行（自动把当前 `.db` 或 `_csv` 目录作为 `sys.argv[1]` 传入）；若未配置 `python_path` 或脚本异常退出，界面会弹出明确错误提示。
5. **`File → Python Ignore *.db`** 复选框用于切换 `Load *.py` 优先传入 `.db` 还是 `_csv` 目录。

#### MATLAB 分析
- 需要更深层的控制仿真或信号处理时，可参考 [`matlab/`](matlab/) 目录下的脚本读取导出的 `.db` 数据。

---

### 5. 系统托盘常驻与本地 MCP 服务（AI 联动排障）

ArduPilotLog 支持像 Snow Shot 一样常驻系统托盘（任务栏右下角）并内置仅监听 `127.0.0.1` 的 **本地 MCP（Model Context Protocol）Server**，让本地 AI 客户端（Antigravity、Cursor、Claude Code、Windsurf、Cline、Claude Desktop 等）直接读取当前内存中的飞控日志、查参数/事件、操控主窗口绘图与缩放、截取画布 PNG 看图诊断，以及执行裁剪与导出。

#### 开启托盘常驻与 MCP
- **`Tools → Minimize to Tray`**（对应 `settings.json` 的 `"minimize_to_tray": true`）：开启后点右上角 `×` 隐藏到系统托盘而非退出；双击托盘图标还原主窗口，右键托盘选择 **`Quit`** 真正退出。
- **`Tools → Enable MCP Server`**（托盘右键菜单同步可勾选；对应 `"mcp_enabled": true`、`"mcp_port": 28765`）：启动本地 Streamable HTTP MCP 服务 `http://127.0.0.1:28765/mcp`（健康检查 `GET /health`）。
- **静默托盘启动**：通过命令行 `ArduPilotLog.exe --tray` 可直接静默驻留托盘且不弹出打开文件框。

#### AI 客户端接入配置
右键右下角托盘图标，直接点击 **`Copy MCP Config (HTTP)`** 或 **`Copy MCP Config (stdio bridge)`** 即可一键复制配置：

- **Streamable HTTP 方式**（推荐，Cherry Studio、Antigravity、Cursor、Claude Code、Windsurf、Cline、VS Code 原生支持）：
  ```json
  {
    "mcpServers": {
      "ardupilotlog": {
        "type": "streamableHttp",
        "url": "http://127.0.0.1:28765/mcp"
      }
    }
  }
  ```
- **stdio 桥接方式**（兼容仅支持 `command` 的客户端如 Claude Desktop，直接复用同一个 exe，无额外二进制）：
  ```json
  {
    "mcpServers": {
      "ardupilotlog": {
        "command": "D:/path/to/ArduPilotLog.exe",
        "args": ["--mcp-bridge", "--port", "28765"]
      }
    }
  }
  ```

#### 内置 MCP 工具一览（15 个）

| 分组 | 工具名 |
|---|---|
| **日志与结构** | `get_status`、`open_log`、`list_tables`、`get_table_fields`（含 `c/C/e/E` 自动 `/100.0` 标注） |
| **飞控数据直查** | `get_params`（`PARM` 模糊查询与飞行中参数变更检测）、`get_events`（`MSG`/`MODE`/`EV` 时间线）、`query_series`（精确统计与降采样点） |
| **主窗口绘图与看图** | `plot_fields`、`load_conf`、`set_time_range`、`clear_plot`、`capture_plot`（返回 MCP 标准 PNG `image` 块） |
| **裁剪与导出** | `trim_log`、`export_db`、`export_csv` |

---

## 二进制日志解码规则（重点说明！）

> [!IMPORTANT]
> **关于 `c`、`C`、`e`、`E` 格式字符的自动 `/ 100.0` 缩放操作**
>
> 在 ArduPilot DataFlash 二进制日志中，格式字符 **`c`**、**`C`**、**`e`**、**`E`** 对应的原始整数是按 **`× 100`** 存储的（例如厘度、厘米等）。**ArduPilotLog 在解码阶段已经自动对这四类字段执行了 `/ 100.0` 换算（`raw / 100.0`）！**
>
> 该 `/ 100.0` 换算在软件的全部输出路径中保持一致：
> 1. **软件内直接绘图**（`APLDataCache::getData`）
> 2. **导出 SQLite `.db`**（`APLDataCache::parseBinaryData`，列类型为 `REAL`）
> 3. **导出 CSV 文件**（`APLDataCache::exportToFile`）
>
> **特别提醒**：后续在 **Python / MATLAB / SQL** 中读取本软件导出的 `.db` 或 `.csv` 时，**切勿对 `c` / `C` / `e` / `E` 字段再次除以 100**，否则会导致数值缩小 100 倍！
> 同时请注意：**`L`**（经纬度 `int32`，`度 × 1e7`）在解码时**不做缩放**，仍保持原始整数（`INTEGER`），如需度为单位请自行除以 `1e7`。

### 完整格式字符解码对照表

| 格式字符 | 字节数 | 原始 C 类型 | 本软件解码规则 | SQLite 列类型 | 说明 |
|---|---|---|---|---|---|
| **`c`** | 2 | `int16_t` | **`原始值 / 100.0`** | `REAL` | **自动除以 100**（如 `ATT.Roll`、`ATT.Pitch`，厘度 → 度） |
| **`C`** | 2 | `uint16_t` | **`原始值 / 100.0`** | `REAL` | **自动除以 100**（如 `ATT.Yaw`、`ATT.DesYaw`） |
| **`e`** | 4 | `int32_t` | **`原始值 / 100.0`** | `REAL` | **自动除以 100**（有符号 32 位 `×100` 数值） |
| **`E`** | 4 | `uint32_t` | **`原始值 / 100.0`** | `REAL` | **自动除以 100**（无符号 32 位 `×100` 数值） |
| **`L`** | 4 | `int32_t` | 原始整数（**不缩放**） | `INTEGER` | 经纬度（`deg × 1e7`），如需换算成度请自行 `/ 1e7` |
| **`a`** | 64 | `int16_t[32]` | **展开为 32 列** | `INTEGER` × 32 | 在 DB 和 CSV 中按 `<字段名>0` ~ `<字段名>31` 展开；不支持作为单标量直接绘图 |
| `b` / `B` | 1 | `int8_t` / `uint8_t` | 原始整数 | `INTEGER` | — |
| `M` | 1 | `uint8_t` | 原始整数 | `INTEGER` | ArduPilot 飞行模式编号 |
| `h` / `H` | 2 | `int16_t` / `uint16_t` | 原始整数 | `INTEGER` | — |
| `i` / `I` | 4 | `int32_t` / `uint32_t` | 原始整数 | `INTEGER` | 旧版日志中 `TimeMS` 也采用 `I` |
| `q` / `Q` | 8 | `int64_t` / `uint64_t` | 原始整数 | `INTEGER` | `TimeUS`（微秒）采用 `Q` |
| `f` | 4 | `float` | IEEE 754 单精度浮点 | `REAL` | 导出 CSV 时过滤 `NaN`/`Inf` 为 `0.0`（保留 9 位有效数字） |
| `d` | 8 | `double` | IEEE 754 双精度浮点 | `REAL` | 导出 CSV 时过滤 `NaN`/`Inf` 为 `0.0`（保留 15 位有效数字） |
| `n` / `N` / `Z` | 4 / 16 / 64 | `char[4/16/64]` | UTF-8 字符串 | `TEXT` | 导出 CSV 时含 `,` / `"` / 换行会自动加引号转义 |

---

## 配置文件说明

### `settings.json`（位于可执行文件运行目录）
首次运行自动生成，界面修改时通过 `QJsonDocument` 规范写回：

```json
{
    "opendir": "D:/Log",
    "table_split": false,
    "save_csv": false,
    "trim_from": 0,
    "trim_to": 0,
    "filter_file": null,
    "python_path": "C:/ProgramData/anaconda3/python.exe",
    "python_ingnore_db": false,
    "minimize_to_tray": false,
    "mcp_enabled": false,
    "mcp_port": 28765
}
```

| 键名 | 类型 | 默认值 | 说明 |
|---|---|---|---|
| `opendir` | string | `"D:/Log"` | 打开日志对话框的默认起始目录（不存在时回退到桌面）。 |
| `table_split` | bool | `false` | 对应 `Tools → Split Table`，是否按实例拆分消息表。 |
| `save_csv` | bool | `false` | 解码完 `.bin` 后是否自动导出 CSV 与 `metadata.json`。 |
| `trim_from` / `trim_to` | int | `0` | 裁剪时间窗（原始 `TimeUS` 或 `TimeMS`），`trim_from < trim_to` 时生效。 |
| `filter_file` | string \| null | `null` | 过滤规则 JSON 文件路径（如 `"settings_filter.json"`），为 `null` 时不过滤。 |
| `python_path` | string \| null | `null` | `File → Load *.py` 使用的 Python 解释器路径。 |
| `python_ingnore_db` | bool | `false` | 对应 `File → Python Ignore *.db`（保留原键名以兼容旧配置）。 |
| `minimize_to_tray` | bool | `false` | 对应 `Tools → Minimize to Tray`，关闭窗口时最小化到系统托盘。 |
| `mcp_enabled` | bool | `false` | 对应 `Tools → Enable MCP Server`，为 `true` 时启动即自动开启本地 MCP 服务。 |
| `mcp_port` | int | `28765` | 本地 Streamable HTTP MCP 监听端口（仅绑定 `127.0.0.1`，范围 `1024`~`65535`）。 |

### `settings_filter.json`（可选消息过滤规则）
支持 `//` 行注释与 `/* */` 块注释；若 `filter_file` 指向的文件不存在，程序会自动创建默认模板并立即生效：

```json
{
    "filter_mode": 0, // 0 = Include（白名单），1 = Exclude（黑名单）
    "include": "ATT, BARO0",
    "exclude": "IMU1, RCOU"
}
```

- 开启 `table_split` 时，可按具体实例表名（如 `BARO0`）或基名（白名单中写 `BARO` 保留全部实例）进行过滤；被过滤掉的实例不会在树或导出文件中残留空表。

---

## 编译与发布

### 环境依赖
- **Qt 6**（`core`、`gui`、`sql`、`qml`、`quick`、`quickwidgets`、`widgets`、`printsupport`）—— 已在 Windows Qt 6.12.0 + MSVC 2022（64 位）及 Ubuntu Linux 下验证。
- 构建方式：`qmake`（`ArduPilotLog.pro`），整体架构参考自 [QGroundControl](https://github.com/mavlink/qgroundcontrol)。

### Windows 编译与绿色免安装发布
1. 用 Qt Creator 打开 `ArduPilotLog.pro` 选择 Qt 6 MSVC2022 64-bit 套件执行 **Release** 构建，或在 VS x64 开发者命令行运行：
   ```bat
   qmake ArduPilotLog.pro -spec win32-msvc
   jom -f Makefile.Release
   ```
2. **自动部署**：`APLSetup.pri` 已在 `QMAKE_POST_LINK` 配置自动执行 `windeployqt --no-compiler-runtime --qmldir=src`，编译完成后的 `build/.../release/` 目录可直接整包复制使用。
   - 注意：目标电脑需安装 **VC++ 2015–2022 Redistributable (x64)**（或将 `vcruntime140.dll`、`vcruntime140_1.dll`、`msvcp140.dll` 复制到 `ArduPilotLog.exe` 同目录）。
3. **Linux / Ubuntu**：快捷方式与启动脚本见 [`deploy/`](deploy/) 和 [`doc/快捷方式建立说明.md`](doc/快捷方式建立说明.md)。

---

## 项目缘起与交流

关于软件最初的由来、QGC 学习心得、历史截图与作者联系方式，请查看 **[项目初始功能](doc/README_Initial.md)**。
