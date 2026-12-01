# ArduPilotLog

> **Language / Documentation**
> - **[中文文档 (README_CN.md)](README_CN.md)**
> - **[项目初始功能 / Initial Features (Original README)](doc/README_Initial.md)**
> - **[Settings & Detailed Reference (CN)](README_设置与功能说明.md)**

**ArduPilotLog** is a lightweight, fast desktop log plotting and data-export tool for **ArduPilot** DataFlash binary logs (`*.bin` / `*.BIN`) and exported CSV folders (`*.csv`), built with **Qt 6 (Widgets + QML)**, **QCustomPlot**, and **SQLite**.

It is designed to open flight logs quickly, plot curves without UI freezes, trim time windows, split multi-instance sensor messages, save/replay reusable plotting scripts (`.conf` / Python), and convert binary logs cleanly into **SQLite (`.db`)** or **CSV** for MATLAB, Python, Excel, or SQLite tools.

---

## Key Capabilities & Data Flow

```text
*.bin / *.csv
   │
   ▼  (Background worker thread: APLReadWorker)
APLDataCache (In-memory binary row cache, optional Split Table / Filter / Trim)
   ├──► Click-to-Plot (Left message tree -> QCustomPlot)
   ├──► Data Analyze Panel (10-channel Scale / Offset / Style / Color fine-tuning)
   ├──► .conf Script Plotting (Reusable recipes + horizontal reference lines)
   ├──► Export *.db (SQLite database: maintable + per-message sub-tables)
   ├──► Export *.csv (<log>_csv/*.csv + metadata.json)
   ├──► Generate & Run Python Scripts (PyTool/ + utilities/LogDBParser & LogCSVParser)
   └──► System Tray + Built-in Local MCP Server (127.0.0.1:28765/mcp & --mcp-bridge)
```

---

## Quick Start & How to Use

### 1. Opening a Log (`File → Open ArduPilotLog`)

- On startup, ArduPilotLog opens a file dialog targeting `opendir` from `settings.json` (falls back to Desktop if missing). Cancelling the dialog keeps any currently loaded log intact.
- **Binary Mode (`*.bin` / `*.BIN`)**: Decodes in a background thread with a progress bar. The X-axis automatically adapts to `TimeUS` (microseconds) or `TimeMS` (milliseconds) and switches display format between `Time (Min:S.MS)` (< 1 hour) and `Time (H:Min:S.MS)` (≥ 1 hour).
- **CSV Mode (`*.csv` / `*.CSV`)**: Selecting any `.csv` file loads all `*.csv` files in that directory as message tables. Export/Trim/Split menu items are hidden automatically and `Python Ignore *.db` is checked.

---

### 2. Three Plotting Workflows

#### A. Click-to-Plot (Fast Exploration)
1. Expand any message in the left message tree and check one or more fields to plot them immediately.
2. **Preserve Zoom & Colors**:
   - Adding a new curve while already zoomed in keeps your current **X-axis zoom window** and auto-scales Y.
   - Unchecking a single curve removes only that curve without redrawing or shifting the colors of the remaining curves.
3. **Plot Interactions**:
   - **Drag** to pan, **Mouse Wheel** to zoom, **Click** to select a curve.
   - **Right-click menu**:
     - `Clear` — Clear all curves and uncheck the tree.
     - `Reset graph` — Reset both X and Y axes to fit all data.
     - `zoom X` / `zoom Y` / `Zoom All` — Restrict mouse-wheel zoom to X only, Y only, or both axes.
4. **Split Table (`Tools → Split Table`)**:
   - For multi-instance messages whose second field is an instance identifier (`I`, `Instance`, `C`, `IMU`, `Type`, `Id`, excluding `EV`/`MULT`/`UNIT`), enabling **Split Table** splits them into independent per-instance tables (`BARO` → `BARO0`, `BARO1`; `IMU` → `IMU0`, `IMU1`).
   - The message tree displays them as a 3-level hierarchy (`Base Name → Instance → Field`), while legends, DB/CSV exports, and Python scripts use the internal table name (e.g., `BARO0.Alt`).

#### B. Data Analyze Panel (`Tools → Data Analyze`)
A 10-channel QML panel for precise multi-curve alignment and comparison:

| Column | Description |
|---|---|
| **State** | Toggle visibility for each row (`1`–`10` = visible, `hide` = hidden). |
| **Table / Field** | Select the real table name (e.g., `BARO0` when Split Table is on) and field. |
| **Scale** | Y-axis scaling factor (`y = (raw + Y+) × Scale`), supporting up to **6 significant digits** (e.g., `0.017453` for deg→rad). |
| **X+ / Y+** | Horizontal (raw time offset) and vertical offsets for phase alignment or stacking. |
| **Line** | Line/marker style (`Normal`, `Line1`–`Line3`, `Dot1`–`Dot3`, `Mark1`–`Mark3`). |
| **Color** | 10 predefined colors; colors already used by visible rows are hidden from other rows' dropdowns. |

- Changes in `Scale` / `X+` / `Y+` apply automatically on **Enter** or **focus loss**.
- Bottom buttons: **`Init`** (reset all channels) and **`Hide All`** (hide all channels in one pass).

#### C. `.conf` Script Plotting (`File → Load *.conf`)
Save repeatable debugging views as plain-text `.conf` files (32 built-in ArduPilot examples are in [`conf/`](conf/)).

```text
# Comments start with '#' (blank lines and surrounding spaces are ignored)

# 1. Basic curve: Table.Field.LineStyle.Color
ATT.DesRoll.0.0
ATT.Roll.0.2

# 2. Scaled / shifted curve: Table.Field.LineStyle.Color(Scale, OffsetX, OffsetY)
ATT.DesYaw.0.0(0.01745329252, 0, 0)
IMU.AccX.0.1(0.2, 0, 101070)

# 3. Horizontal reference line: <const> Table:Value LineStyle.Color  (or <> Table:Value LineStyle.Color)
<const> BARO:200 0.0
<> PIDY:0.465421133865 0.6
```

- **LineStyle (`0`–`9`)**: `0` Normal · `1` Bold (2px) · `2` Shaded · `3` Bold+Shaded · `4` Dashed · `5` Bold Dotted · `6` Dash-Dot+Shaded · `7` Line+Hollow Circle · `8` Line+Filled Disc · `9` Hollow Circle Only
- **Color (`0`–`9`)**: `0` Red · `1` Green · `2` Blue · `3` Purple · `4` Brown · `5` Pink · `6` DeepSkyBlue · `7` Orange · `8` DarkCyan · `9` Gold
- The `.conf` directory is remembered automatically via `confdir.txt` (or `<log_dir>/conf/` if present).

---

### 3. Time Tracer (`Show TimeUS`) & Time-Window Trimming (`Trim`)

1. Enable **`Tools → Show TimeUS`**: a red dashed cursor line follows the mouse and displays the exact timestamp at the top of the plot (`us` for `TimeUS` logs, `ms` for `TimeMS` logs).
2. **Left-click** two points on the plot to place two fixed red dashed markers (automatically keeps the two most recent clicks).
   - Once two markers are placed, the 2nd marker automatically displays the elapsed duration **`(Δt: X.XXX s)`**, and the sorted start/end timestamps are staged as `trim_from` / `trim_to`.
3. Click **`File → Trim`**: writes `trim_from` / `trim_to` to `settings.json` and re-decodes the log keeping only data inside `[trim_from, trim_to]`.
   - Metadata/parameter messages (`PARM`, `FMTU`, `UNIT`, `MULT`) are **automatically exempted and preserved**.
4. Exporting after Trim appends `_trim` to the output `.db` / `_csv` name.
5. **Reset Trim**: Disable `Show TimeUS` (or click `Clear` to remove markers) and click **`File → Trim`** again to reset `trim_from = 0, trim_to = 0` and restore the full log.

---

### 4. Exporting Data & Python / MATLAB Integration

#### Export to SQLite (`File → Export *.db`)
- Exports all cached message tables into a single SQLite file (default name: `<log>[_<filter>-<mode>][_trim].db`) in a background thread with progress bar feedback.
- Contains `maintable` (message ID, length, name, format, labels) plus one SQL table per message (`LineNo INTEGER PRIMARY KEY` + message columns).

#### Export to CSV (`File → Export *.csv`)
- Exports into `<log>_csv/` with one `<MessageName>.csv` per message plus `metadata.json`.
- Also supports automatic CSV export on every `.bin` load by setting `"save_csv": true` in `settings.json`.
- String fields containing commas/quotes/newlines (such as `MSG.Message`) are RFC-quoted to keep CSV columns intact.

#### Python Script Workflow (`Generate .py` & `Load *.py`)
1. Configure `"python_path"` in `settings.json` (e.g., `"C:/ProgramData/anaconda3/python.exe"`).
2. Check the fields of interest in the left message tree.
3. Click **`File → Generate .py for DB`** or **`File → Generate .py for CSV`**:
   - Automatically creates `<log_dir>/PyTool/` and `<log_dir>/PyTool/utilities/` (`LogDBParser.py`, `LogCSVParser.py`, `MathCommon.py`, `utilities.py`) along with example scripts.
   - Generates `generated_for_db.py` or `generated_for_csv.py` inside `PyTool/`, reading each selected message table once and binding columns to Python variables.
4. Customize the script with matplotlib / numpy and run it directly via **`File → Load *.py`** (passing the `.db` file or `_csv` folder automatically as `sys.argv[1]`). If `python_path` is invalid or the script exits with an error, a dialog displays the diagnostic output.
5. Check/uncheck **`File → Python Ignore *.db`** to control whether `Load *.py` prefers `.db` or `_csv`.

#### MATLAB Integration
- See [`matlab/`](matlab/) for scripts that load exported `.db` logs into MATLAB for filtering or control-system simulation.

---

### 5. System Tray Residency & Local MCP Server (AI Integration)

ArduPilotLog can reside in the system tray (bottom-right taskbar) and run a built-in **local MCP (Model Context Protocol) server** bound strictly to `127.0.0.1`, enabling local AI assistants (Antigravity, Cursor, Claude Code, Windsurf, Cline, Claude Desktop, etc.) to inspect loaded logs, plot curves in the live window, capture PNG charts, trim, and export data.

#### Enabling System Tray & MCP
- **`Tools → Minimize to Tray`** (`settings.json`: `"minimize_to_tray": true`): clicking the window close button (`×`) hides ArduPilotLog to the system tray instead of exiting. Double-click the tray icon to restore; right-click → **Quit** to exit completely.
- **`Tools → Enable MCP Server`** (also in the tray context menu; `settings.json`: `"mcp_enabled": true`, `"mcp_port": 28765`): starts the local Streamable HTTP MCP server at `http://127.0.0.1:28765/mcp` (health check at `GET /health`).
- **Silent Tray Startup**: launch with `ArduPilotLog.exe --tray` to start directly in the system tray without popping up the Open File dialog.

#### Connecting Your AI Client
Right-click the system tray icon and choose **`Copy MCP Config (HTTP)`** or **`Copy MCP Config (stdio bridge)`**, or paste manually:

- **Streamable HTTP** (recommended — Cherry Studio, Antigravity, Cursor, Claude Code, Windsurf, Cline, VS Code):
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
- **stdio Bridge** (for stdio-only clients such as Claude Desktop — uses the same single executable, no extra binary):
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

#### Built-in MCP Tools (15 Tools)

| Category | Tools |
|---|---|
| **Log & Schema** | `get_status`, `open_log`, `list_tables`, `get_table_fields` (includes `c/C/e/E` `/100.0` notes) |
| **Direct Data Queries** | `get_params` (`PARM` search + in-flight change detection), `get_events` (`MSG`/`MODE`/`EV` timeline), `query_series` (exact stats + downsampled points) |
| **Live Plot & Vision** | `plot_fields`, `load_conf`, `set_time_range`, `clear_plot`, `capture_plot` (returns PNG as MCP `image` block) |
| **Trim & Export** | `trim_log`, `export_db`, `export_csv` |

---

## Binary Log Decoding Rules (Important!)

> [!IMPORTANT]
> **Automatic `/ 100.0` Scaling for `c`, `C`, `e`, `E` Format Types**
>
> During binary decoding, ArduPilot DataFlash format characters **`c`**, **`C`**, **`e`**, and **`E`** (which ArduPilot stores as scaled integers `× 100`, e.g., centidegrees / centimeters / centivolts) are **automatically divided by `100.0` (`raw_value / 100.0`)**!
>
> This `/ 100.0` conversion is applied consistently across **all** outputs of ArduPilotLog:
> 1. **In-app plotting** (`APLDataCache::getData`)
> 2. **SQLite `.db` export** (`APLDataCache::parseBinaryData` → stored as `REAL`)
> 3. **CSV export** (`APLDataCache::exportToFile`)
>
> **Do NOT divide `c` / `C` / `e` / `E` columns by 100 again** in your downstream Python, MATLAB, or SQL scripts!
> Conversely, note that **`L`** (`int32` latitude/longitude stored as `deg × 1e7`) is **NOT** scaled during decoding and remains a raw `INTEGER`.

### Full Format Character Reference

| Format Char | Size (Bytes) | Raw Binary Type | Decoding Behavior in ArduPilotLog | SQLite Column Type | Notes |
|---|---|---|---|---|---|
| **`c`** | 2 | `int16_t` | **`raw / 100.0`** | `REAL` | **Scaled by `1/100`** (e.g., `ATT.Roll`, `ATT.Pitch`, centidegrees → degrees) |
| **`C`** | 2 | `uint16_t` | **`raw / 100.0`** | `REAL` | **Scaled by `1/100`** (e.g., `ATT.Yaw`, `ATT.DesYaw`) |
| **`e`** | 4 | `int32_t` | **`raw / 100.0`** | `REAL` | **Scaled by `1/100`** (signed 32-bit `×100` value) |
| **`E`** | 4 | `uint32_t` | **`raw / 100.0`** | `REAL` | **Scaled by `1/100`** (unsigned 32-bit `×100` value) |
| **`L`** | 4 | `int32_t` | Raw integer (**no scaling**) | `INTEGER` | Latitude/Longitude (`deg × 1e7`); divide by `1e7` yourself if degrees are needed |
| **`a`** | 64 | `int16_t[32]` | **Expanded into 32 columns** | `INTEGER` × 32 | Exported as `<label>0` .. `<label>31` in both SQLite DB and CSV; not directly plottable as a single scalar |
| `b` / `B` | 1 | `int8_t` / `uint8_t` | Raw integer | `INTEGER` | — |
| `M` | 1 | `uint8_t` | Raw integer | `INTEGER` | ArduPilot flight mode number |
| `h` / `H` | 2 | `int16_t` / `uint16_t` | Raw integer | `INTEGER` | — |
| `i` / `I` | 4 | `int32_t` / `uint32_t` | Raw integer | `INTEGER` | `I` is also used for `TimeMS` in legacy logs |
| `q` / `Q` | 8 | `int64_t` / `uint64_t` | Raw integer | `INTEGER` | `Q` is used for `TimeUS` (microseconds) |
| `f` | 4 | `float` | IEEE 754 float | `REAL` | `NaN`/`Inf` replaced with `0.0` in CSV export (9 significant digits) |
| `d` | 8 | `double` | IEEE 754 double | `REAL` | `NaN`/`Inf` replaced with `0.0` in CSV export (15 significant digits) |
| `n` / `N` / `Z` | 4 / 16 / 64 | `char[4/16/64]` | UTF-8 string | `TEXT` | RFC-quoted in CSV export if containing `,`, `"`, or newlines |

---

## Configuration Files

### `settings.json` (in executable working directory)
Auto-created on first run and updated cleanly via `QJsonDocument`:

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

| Key | Type | Default | Description |
|---|---|---|---|
| `opendir` | string | `"D:/Log"` | Initial directory for the Open Log dialog (falls back to Desktop if absent). |
| `table_split` | bool | `false` | Mirrors `Tools → Split Table`. Splits multi-instance messages by instance ID. |
| `save_csv` | bool | `false` | Automatically exports CSV + `metadata.json` after decoding any `.bin` file. |
| `trim_from` / `trim_to` | int | `0` | Trim window in raw log timestamps (`TimeUS` or `TimeMS`). Active when `trim_from < trim_to`. |
| `filter_file` | string \| null | `null` | Path to message filter JSON (e.g., `"settings_filter.json"`). `null` disables filtering. |
| `python_path` | string \| null | `null` | Path to Python executable used by `File → Load *.py`. |
| `python_ingnore_db` | bool | `false` | Mirrors `File → Python Ignore *.db` (key spelling kept for backward compatibility). |
| `minimize_to_tray` | bool | `false` | Mirrors `Tools → Minimize to Tray`. Hides window to system tray on close. |
| `mcp_enabled` | bool | `false` | Mirrors `Tools → Enable MCP Server`. Auto-starts local MCP server on launch when `true`. |
| `mcp_port` | int | `28765` | Localhost (`127.0.0.1`) port for the built-in Streamable HTTP MCP server (`1024`–`65535`). |

### `settings_filter.json` (Optional Message Filter)
Supports `//` single-line and `/* */` block comments. Auto-created if `filter_file` points to a non-existent path:

```json
{
    "filter_mode": 0, // 0 = Include (whitelist), 1 = Exclude (blacklist)
    "include": "ATT, BARO0",
    "exclude": "IMU1, RCOU"
}
```

- When `table_split` is `true`, you can filter either by specific instance name (e.g., `BARO0`) or base name (e.g., `BARO` in Include mode); filtered-out instances will not appear in the tree or exported DB/CSV.

---

## Building & Deployment

### Prerequisites
- **Qt 6** (`core`, `gui`, `sql`, `qml`, `quick`, `quickwidgets`, `widgets`, `printsupport`) — tested with Qt 6.12.0 + MSVC 2022 (x64) on Windows, and Qt 6 on Ubuntu Linux.
- Build system: `qmake` (`ArduPilotLog.pro`). Architecture is inspired by [QGroundControl](https://github.com/mavlink/qgroundcontrol).

### Build Steps (Windows / Qt Creator or CLI)
1. Open `ArduPilotLog.pro` in Qt Creator (select Qt 6 MSVC2022 64-bit kit) and build **Release**, or run via Visual Studio x64 Developer Command Prompt:
   ```bat
   qmake ArduPilotLog.pro -spec win32-msvc
   jom -f Makefile.Release
   ```
2. **Automatic Portable Packaging**: `APLSetup.pri` runs `windeployqt --no-compiler-runtime --qmldir=src` in `QMAKE_POST_LINK`. The resulting `build/.../release/` folder is ready to copy and run directly.
   - Note: Target Windows machines need the **VC++ 2015–2022 Redistributable (x64)** (or copy `vcruntime140.dll`, `vcruntime140_1.dll`, `msvcp140.dll` next to `ArduPilotLog.exe`).
3. **Linux / Ubuntu**: See [`deploy/`](deploy/) and [`doc/快捷方式建立说明.md`](doc/快捷方式建立说明.md) for desktop launcher setup.

---

## Background & Contact

For the original story behind this project, QGC learning notes, and legacy screenshots, see **[项目初始功能 / Initial Features](doc/README_Initial.md)**.
