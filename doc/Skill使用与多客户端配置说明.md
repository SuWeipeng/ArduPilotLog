# `ardupilot-log-guide` Skill 多客户端使用与 `.gitignore` 说明

> Skill 位置：[`.agents/skills/ardupilot-log-guide/`](../.agents/skills/ardupilot-log-guide/SKILL.md)  
> 适用范围：基于 ArduPilotLog / PyTool MCP 分析 ArduCopter 飞行日志（`.bin` / `.db` / `.csv`）

---

## 一、各客户端目录兼容性速查

本 Skill 遵循开放的 **Agent Skills (`SKILL.md` + `references/` + `scripts/`)** 规范，目前放在项目根目录 `.agents/skills/ardupilot-log-guide/`：

| 客户端 | 项目级自动发现路径 | 全局复用路径 | 是否直接识别当前 `.agents/skills/` |
| :--- | :--- | :--- | :--- |
| **agy (Antigravity)** | `.agents/skills/<name>/`（也兼容 `.agent/`） | `~/.gemini/config/skills/<name>/` 或 `skills.json` | **是**（开箱即用） |
| **OpenCode** | `.agents/skills/<name>/`、`.opencode/skills/<name>/`、`.claude/skills/<name>/` | `~/.agents/skills/<name>/`、`~/.config/opencode/skills/<name>/` | **是**（开箱即用） |
| **Claude Code (`claude`)** | `.claude/skills/<name>/` | `~/.claude/skills/<name>/` | **否**（需建联接或复制到 `.claude/skills/`） |
| **Cherry Studio** | 视版本/智能体工作区而定，通常走界面导入或全局目录同步 | 软件内管理目录（部分版本联动 `~/.agents/skills` / `~/.claude/skills`） | **通常需手动导入或目录联动** |

---

## 二、分客户端配置与使用方法

### 1. agy (Antigravity)

* **当前工作区直接使用**：只要在 `ArduPilotLog` 仓库目录下启动，Antigravity 会自动发现 `.agents/skills/ardupilot-log-guide/SKILL.md`。平时只注入 `name` 和 `description`，当你提出分析日志、查字段/缩放/枚举/分表问题时按需加载。
* **跨工作区全局复用（在其他目录分析日志时也能用）**：
  * **Windows（PowerShell，推荐目录联接，不依赖盘符解析）**：
    ```powershell
    New-Item -ItemType Directory -Force "$env:USERPROFILE\.gemini\config\skills" | Out-Null
    New-Item -ItemType Junction -Path "$env:USERPROFILE\.gemini\config\skills\ardupilot-log-guide" -Target "D:\github\ArduPilotLog\.agents\skills\ardupilot-log-guide"
    ```
  * **Ubuntu（Bash 软链接）**：
    ```bash
    mkdir -p ~/.gemini/config/skills
    ln -s ~/github/ArduPilotLog/.agents/skills/ardupilot-log-guide ~/.gemini/config/skills/ardupilot-log-guide
    ```
    > 请把 `~/github/ArduPilotLog` 替换为你本机克隆 `ArduPilotLog` 的实际绝对路径。
  * **备选方式（`~/.gemini/config/skills.json`）**：
    ```json
    {
      "entries": [
        {
          "path": "/home/<用户名>/github/ArduPilotLog/.agents/skills"
        }
      ]
    }
    ```
    > 注意：在 Windows 下若 `skills.json` 填写 `"D:/github/ArduPilotLog/.agents/skills"` 未生效（文档中路径规则以 `/` 或 `~/` 开头为准），请直接使用上面的 PowerShell `Junction` 方式。

---

### 2. OpenCode

* **当前工作区直接使用**：OpenCode 原生扫描项目根路径下的 `.agents/skills/<name>/SKILL.md`。在 `ArduPilotLog` 目录下启动 `opencode`，模型即可自动识别并通过内置 `skill` 工具按需加载 `ardupilot-log-guide`。
* **跨工作区全局复用**：在全局 `~/.agents/skills/`（或 `~/.config/opencode/skills/`）建立联接，保持单一文件源：
  * **Windows（PowerShell Junction）**：
    ```powershell
    New-Item -ItemType Directory -Force "$env:USERPROFILE\.agents\skills" | Out-Null
    New-Item -ItemType Junction -Path "$env:USERPROFILE\.agents\skills\ardupilot-log-guide" -Target "D:\github\ArduPilotLog\.agents\skills\ardupilot-log-guide"
    ```
    > 如需兼容部分只读 `.config/opencode/skills` 的版本，也可同样联接到 `"$env:USERPROFILE\.config\opencode\skills\ardupilot-log-guide"`。
  * **Ubuntu（Bash 软链接）**：
    ```bash
    mkdir -p ~/.agents/skills ~/.config/opencode/skills
    ln -s ~/github/ArduPilotLog/.agents/skills/ardupilot-log-guide ~/.agents/skills/ardupilot-log-guide
    # 可选：同时挂到 ~/.config/opencode/skills/
    ln -s ~/github/ArduPilotLog/.agents/skills/ardupilot-log-guide ~/.config/opencode/skills/ardupilot-log-guide
    ```

---

### 3. Claude Code (`claude`)

Claude Code 默认只扫描 **`.claude/skills/`**（项目级）和 **`~/.claude/skills/`**（全局级），**不会自动读取 `.agents/skills/`**。

* **推荐方案 A（全局挂载，任意项目可用，且不污染当前仓库）**：
  * **Windows（PowerShell Junction）**：
    ```powershell
    New-Item -ItemType Directory -Force "$env:USERPROFILE\.claude\skills" | Out-Null
    New-Item -ItemType Junction -Path "$env:USERPROFILE\.claude\skills\ardupilot-log-guide" -Target "D:\github\ArduPilotLog\.agents\skills\ardupilot-log-guide"
    ```
  * **Ubuntu（Bash 软链接）**：
    ```bash
    mkdir -p ~/.claude/skills
    ln -s ~/github/ArduPilotLog/.agents/skills/ardupilot-log-guide ~/.claude/skills/ardupilot-log-guide
    ```
* **方案 B（仅在当前项目挂载）**：
  * **Windows（PowerShell Junction）**：
    ```powershell
    New-Item -ItemType Directory -Force "D:\github\ArduPilotLog\.claude\skills" | Out-Null
    New-Item -ItemType Junction -Path "D:\github\ArduPilotLog\.claude\skills\ardupilot-log-guide" -Target "D:\github\ArduPilotLog\.agents\skills\ardupilot-log-guide"
    ```
  * **Ubuntu（Bash 软链接，在仓库根目录执行）**：
    ```bash
    mkdir -p .claude/skills
    ln -s ../../.agents/skills/ardupilot-log-guide .claude/skills/ardupilot-log-guide
    ```
  > 若采用方案 B，请务必将 `.claude/` 加入 `.gitignore`，避免把本机路径联接提交到 Git。
* **使用方式**：进入 Claude Code 后，既可自然语言提问自动触发，也可直接输入 `/ardupilot-log-guide` 手动调用。

---

### 4. Cherry Studio

Cherry Studio（Windows / Ubuntu 桌面端操作一致）支持 `SKILL.md` 技能规范，通常通过**界面导入**或**全局技能目录同步**管理：

1. **本地文件夹 / 压缩包导入（通用）**：
   * 打开 Cherry Studio → **【设置】→【技能（Skills）】** → 选择本地导入。
   * **注意**：不要只导入单个 `SKILL.md` 文件，必须**整文件夹导入**（或把 `ardupilot-log-guide` 整个目录打成 `.zip` 导入），否则 `references/topics/*.md`、`references/tables/*.md` 和 `scripts/lookup_msg.py` 会缺失。
   * 导入后在列表启用，并在要使用的 **Agent / 助手 →【编辑】→【技能】** 中勾选挂载。
2. **目录联动（若所用版本支持外部技能同步）**：
   * 在 Cherry Studio 的技能设置中开启与 `~/.agents/skills` 或 `~/.claude/skills` 的同步/联动（配合上文 OpenCode / Claude Code 在 Windows 或 Ubuntu 下的联接路径），即可在多个工具间共用同一份 `ardupilot-log-guide` 而无需反复导入。
3. **配合 MCP 与文件工具**：
   * 确保在 Cherry Studio 中同时启用了 `ardupilotlog` / `pytool` MCP，以及允许 Agent 读取工作区文件/执行本地脚本的权限，这样 AI 才能按指引按需读取 `references/` 下的专题与单表手册，或运行 `scripts/lookup_msg.py`。

---

## 三、日常使用提示（全客户端 & 跨平台通用）

* **材料化全部 325 张表（可选）**：当前 `references/tables/` 已包含全量索引 [INDEX.md](../.agents/skills/ardupilot-log-guide/references/tables/INDEX.md) 与 60 张高频核心表，其余冷门表由 `scripts/lookup_msg.py` 实时从 `ardupilot` 源码读取。若你希望离线不跑脚本也能直接读到全部 325 张 `.md`，在终端执行一次：
  * **Windows**：
    ```powershell
    python .agents/skills/ardupilot-log-guide/scripts/sync_from_ardupilot.py --vehicle Copter
    ```
  * **Ubuntu**：
    ```bash
    python3 .agents/skills/ardupilot-log-guide/scripts/sync_from_ardupilot.py --vehicle Copter --ardupilot-dir ~/ardupilot
    ```
* **注意本地路径依赖**：`sync_from_ardupilot.py` 和 `lookup_msg.py` 默认读取 `D:\github\ardupilot`；在 Ubuntu 或其他目录结构的电脑上，执行时传 `--ardupilot-dir <你的ardupilot源码路径>` 即可。

---

## 四、关于 `.gitignore` 的约定（不忽略 `.agents/`）

* **约定**：**不忽略 `.agents/`**，将 [`.agents/skills/ardupilot-log-guide/`](../.agents/skills/ardupilot-log-guide/SKILL.md) 随项目仓库提交共享（性质类似 `doc/` 和 `conf/`）。
* **原因**：该目录只包含 ArduPilot 日志判读文档、字段索引和同步/查表脚本，不含个人配置或密钥；随仓库提交后，所有机器克隆代码即可在 `agy` 与 `OpenCode` 中开箱即用。
* **本机联接与自动缓存提示**：根目录 [`.gitignore`](../.gitignore) 保持不屏蔽 `.agents/`；若本机在项目内额外建了 `.claude/` / `.opencode/` 联接，或本地生成了 `references/generated/` 缓存，可按需在 `.gitignore` 中仅忽略这些本机衍生目录：
  ```gitignore
  # 本机 AI 客户端联接/缓存目录（不忽略 .agents/ 本体）
  .claude/
  .opencode/
  .agents/skills/ardupilot-log-guide/references/generated/
  ```

---

## 五、扩展生成其他机型 Skill（以 Plane / QuadPlane 为例）

现有的 [sync_from_ardupilot.py](../.agents/skills/ardupilot-log-guide/scripts/sync_from_ardupilot.py) 已原生支持 `--vehicle`（如 `Plane`、`Rover`、`Sub`、`Tracker`、`Blimp`）和 `--out-dir` 参数。建议按**独立 Skill 目录**（如 `.agents/skills/ardupilot-plane-log-guide/`）扩展，不要直接覆盖 Copter 目录。

### 1. 为什么要单独建目录而不与 Copter 混放？

实测对比 `D:\github\ardupilot` 源码中的 Copter（325 张表）与 Plane（330 张表）：
* 两者虽有 **302 张共有表**，但有 **28 张 Plane 专属表**（`TECS`、`TEC2~4`、`NTUN`、`AETR`、`ATIS`、`ATRP`、`FWDT`、`PIDG`、`STAT`、`VAR`、`SOAR`/`SORC`，以及 QuadPlane 相关的 `QTUN`、`QPOS`、`QBRK`、`PIQR`/`PIQP`/`PIQY`/`PIQA`、`TILT`、`TSIT`）。
* **存在同名异构表**：例如 `CTUN` 在 Copter 下记录油门与定高（`ThI/ThH/DAlt/Alt`），而在 Plane 下记录固定翼期望/实测滚转俯仰、空速与 TECS（`NavRoll/Roll/NavPitch/Pitch/As/AsT/E2T`）；此外 `MODE.ModeNum` 模式号含义完全不同，`RATE` 在纯固定翼模式下也不记录（仅 QuadPlane 使用）。

### 2. 一键提取 Plane 全量单表文档

* **Windows**：
  ```powershell
  python .agents/skills/ardupilot-log-guide/scripts/sync_from_ardupilot.py `
    --vehicle Plane `
    --out-dir .agents/skills/ardupilot-plane-log-guide
  ```
* **Ubuntu**：
  ```bash
  python3 .agents/skills/ardupilot-log-guide/scripts/sync_from_ardupilot.py \
    --vehicle Plane \
    --ardupilot-dir ~/ardupilot \
    --out-dir .agents/skills/ardupilot-plane-log-guide
  ```
  执行后会在目标目录下自动生成 Plane 全量 **330 张表**（含 82 张可拆实例表标注）的 `.md`、`INDEX.md` 与 `references/generated/tables_plane.json`。

### 3. 复用通用部分并补充 Plane 专题与入口

1. **复制并调整脚本**：将 `scripts/sync_from_ardupilot.py` 和 `scripts/lookup_msg.py` 拷入 `.agents/skills/ardupilot-plane-log-guide/scripts/`：
   * `lookup_msg.py` 中把 `--vehicle` 默认值改为 `Plane`。
   * `sync_from_ardupilot.py` 的 `TOPIC_HINTS` 中补充 Plane 专属表映射（例如将 `TECS/TEC2~4/NTUN/AETR/ATIS/ATRP/PIDG/FWDT/CTUN/ARSP` 归入固定翼控制专题，将 `QTUN/QPOS/QBRK/PIQR/PIQP/PIQY/PIQA/TILT/TSIT` 归入 QuadPlane 专题），然后重跑一次同步脚本即可刷新索引归属。
2. **复用通用专题手册**：直接拷贝并微调 Copter 版的 `01_events_err_mode.md`、`02_imu_vibe_fft.md`、`03_ekf_nav.md`、`04_sensors_gps_mag.md`、`06_power_rc_esc_can.md`、`07_mission_fence_land.md` 到 `references/topics/`。
3. **新增 Plane 专属专题与注释**：
   * 编写 `05_fixedwing_tecs_nav.md`（串联 `CTUN` + `TECS/TEC2~4` + `NTUN` + `ARSP` + `AETR` + `PIDR/P/Y/G`）。
   * 若飞垂起固定翼，编写 `08_quadplane_vtol_transition.md`（串联 `QTUN` + `QPOS` + `QBRK` + `PIQR/P/Y/A` + `TILT` + `TSIT` + `RATE`）。
   * 在 `references/tables/MODE.md`、`CTUN.md`、`ARSP.md` 的 `<!-- MANUAL-NOTES:START/END -->` 区块补充 Plane 模式号（`0=MANUAL`、`5=FBWA`、`10=AUTO`、`11=RTL`、`12=LOITER`、`15=GUIDED`、`17=QSTABILIZE`、`19=QLOITER`、`20=QRTL`）与空速/TECS 判读要点。
4. **编写 Plane 版 `SKILL.md`**：
   * 将 `name` 设为 `ardupilot-plane-log-guide`，在 `description` 中明确限定用于 **`ArduPlane / QuadPlane`** 固定翼日志（同时建议把 Copter 版 `SKILL.md` 的 `description` 相应限定为 `ArduCopter`），避免两个 Skill 同时触发冲突；
   * 保留 `SKILL.md` 中的 `table_split` 拆表规则与 `c/C/e/E` 缩放规则（由 `ArduPilotLog` 决定，全机型通用）。
5. **多客户端同步挂载**：参照本文第二节，为新目录 `.agents/skills/ardupilot-plane-log-guide` 在各客户端建好对应联接或导入即可。
