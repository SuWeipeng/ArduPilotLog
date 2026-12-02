#!/usr/bin/env python3
"""
Sync ArduCopter log message definitions from a local ArduPilot source tree
into `.agents/skills/ardupilot-log-guide/references/tables/`.

Features:
1. Reuses `Tools/autotest/logger_metadata/parse.py` directly without modifying
   the ArduPilot repository, patching `enum_parse` and missing descriptions
   gracefully for local/custom macros.
2. Marks every table explicitly with ArduPilotLog `table_split` rules
   (exact match to `APLDataCache.cpp` headers[1] in
   {I, Instance, C, IMU, Type, Id} excluding {EV, MULT, UNIT}).
3. Marks ArduPilotLog decoding scaling rules per field (`c/C/e/E` already
   divided by 100.0, `L` stays int32 * 1e7, `a` expands to 32 columns).
4. Preserves any manual Chinese notes below `<!-- MANUAL-NOTES:START -->`
   across re-runs.
"""

from __future__ import annotations

import argparse
import io
import json
import os
import re
import sys
from pathlib import Path
from typing import Any


SPLIT_INSTANCE_HEADERS = {"I", "Instance", "C", "IMU", "Type", "Id"}
SPLIT_EXCLUDED_MSGS = {"EV", "MULT", "UNIT"}

FORMAT_LABELS = {
    "a": "int16[32]",
    "b": "int8",
    "B": "uint8",
    "h": "int16",
    "H": "uint16",
    "i": "int32",
    "I": "uint32",
    "f": "float",
    "d": "double",
    "n": "char[4]",
    "N": "char[16]",
    "Z": "char[64]",
    "c": "int16*100",
    "C": "uint16*100",
    "e": "int32*100",
    "E": "uint32*100",
    "L": "int32(lat/lon)",
    "M": "uint8(mode)",
    "q": "int64",
    "Q": "uint64",
}

TOPIC_HINTS = {
    "01_events_err_mode": {
        "EV", "ERR", "MODE", "ARM", "MSG", "PARM", "FMT", "FMTU", "UNIT", "MULT",
        "DSF", "PM", "MCU", "POWR", "VER", "ORGN", "MAV", "MAVC",
        "FILE", "RAD", "RALLY", "MON", "LDET", "HEAT", "WDOG",
    },
    "02_imu_vibe_fft": {
        "IMU", "IMU2", "IMU3", "ACC", "ACC1", "ACC2", "ACC3", "GYR", "GYR1", "GYR2", "GYR3",
        "VIBE", "ISBH", "ISBD", "FTN", "FTN1", "FTN2", "FTN3", "FTNS", "FCN", "FCNS",
        "RAW1", "RAW2", "RAW3", "IMUDT",
    },
    "03_ekf_nav": {
        "XKF0", "XKF1", "XKF2", "XKF3", "XKF4", "XKF5", "XKFA", "XKFM", "XKFS", "XKT", "XKV1", "XKV2",
        "XKQ", "XKFD", "XKTV", "XKY0", "XKY1",
        "NKF0", "NKF1", "NKF2", "NKF3", "NKF4", "NKF5", "NKQ", "NKT", "NKY0", "NKY1",
        "AHR2", "ATT", "POS", "TERR", "HOME", "EAHR", "EAHV", "VISO", "VISP", "VISV",
    },
    "04_sensors_gps_mag": {
        "GPS", "GPA", "GPS2", "GPA2", "UBX1", "UBX2", "UBXT", "GRAW", "GRXH", "GRXS", "GPYW",
        "MAG", "MAG2", "MAG3", "MAGH", "BARO", "BARD", "ARSP", "RFND", "SURF", "BCN", "OF", "FHLD", "FHXY",
        "RPM", "TEMP", "HYGR",
    },
    "05_attitude_rate_pid": {
        "ATT", "ANG", "RATE", "PIDR", "PIDP", "PIDY", "PIDA", "PIDN", "PIDE", "PIDD", "PIDS", "PIDW",
        "PSC", "PSCD", "PSCE", "PSCN", "PSOD", "PSOE", "PSON", "PSOT",
        "CTUN", "NTUN", "ATUN", "ATDE", "ATSC", "MOTB", "RTDT", "SRTL", "GUIA", "GUIP", "ADSB",
        "L1C", "L1F", "CC", "CP", "MPCE", "MPCN", "MPCZ", "SIDD", "SIDS",
    },
    "06_power_rc_esc_can": {
        "BAT", "BCL", "BCL2", "CURR", "ESC", "ESCX", "EDT2", "RCI2", "RCIN", "RCDA", "RCO2", "RCO3", "RCOU",
        "RSSI", "CANF", "CANS", "CAND", "CANH", "CAFD", "CSRV", "CSCU", "FTSF", "POWR", "MCU", "AUXF", "RELY",
    },
    "07_mission_fence_land": {
        "CMD", "MISE", "FENCE", "FNCE", "FENC", "OABR", "OADJ", "OAVG", "SA", "PRX", "PRXR",
        "PL", "LAND", "LDET", "CAM", "TRIG", "MNT", "WINC", "LGR",
    },
}

TOPIC_TITLES = {
    "01_events_err_mode": "01 · 事件/错误/模式/系统健康",
    "02_imu_vibe_fft": "02 · IMU/振动/FFT/陷波滤波",
    "03_ekf_nav": "03 · EKF/姿态/导航融合",
    "04_sensors_gps_mag": "04 · GPS/磁罗盘/气压/测距/光流/BCN",
    "05_attitude_rate_pid": "05 · 姿态/角速度/位置PID控制",
    "06_power_rc_esc_can": "06 · 电池/遥控/舵机电机/ESC/CAN",
    "07_mission_fence_land": "07 · 航点任务/避障/围栏/精准降落",
}


def load_ardupilot_metadata(ardupilot_dir: Path, vehicle: str) -> tuple[list[Any], dict[str, Any], dict[str, str], str]:
    logger_meta_dir = ardupilot_dir / "Tools" / "autotest" / "logger_metadata"
    if not logger_meta_dir.is_dir():
        raise FileNotFoundError(f"Cannot find logger_metadata directory: {logger_meta_dir}")

    sys.path.insert(0, str(logger_meta_dir))
    import enum_parse  # type: ignore
    import parse  # type: ignore

    # Patch EnumDocco to skip macro/C++ constructs it wasn't written for and handle UTF-8 cleanly on Windows.
    orig_match = enum_parse.EnumDocco.match_enum_line

    def safe_match_enum_line(self, line: str):
        try:
            return orig_match(self, line)
        except ValueError:
            return (None, None, None)

    enum_parse.EnumDocco.match_enum_line = safe_match_enum_line

    orig_enums_from_file = enum_parse.EnumDocco.enumerations_from_file

    def safe_enums_from_file(self, source_file: str):
        # Ensure UTF-8 reading on Windows by temporarily wrapping open in module globals if needed
        try:
            return orig_enums_from_file(self, source_file)
        except UnicodeDecodeError:
            return []

    enum_parse.EnumDocco.enumerations_from_file = safe_enums_from_file

    # Patch parse.py open calls indirectly by capturing doccos via a custom emitter
    captured: dict[str, Any] = {}

    class CaptureEmitter:
        def __init__(self):
            self.git_sha = None
            self.git_branch = None

        def emit(self, doccos, enumerations):
            captured["doccos"] = doccos
            captured["enumerations"] = enumerations

    # Also patch LoggerDocco to tolerate plain comments inside @LoggerMessage blocks
    # and field-order warnings on custom local messages without exiting.
    orig_set_field_names = parse.LoggerDocco.Docco.set_field_names

    def safe_set_field_names(self, fields):
        try:
            orig_set_field_names(self, fields)
        except SystemExit:
            print(f"[warn] field name mismatch in {self.name}, keeping parsed order", file=sys.stderr)

    parse.LoggerDocco.Docco.set_field_names = safe_set_field_names

    class SafeLoggerDocco(parse.LoggerDocco):
        def __init__(self, veh: str):
            super().__init__(veh)
            self.emitters = [CaptureEmitter()]

        def parse_file(self, filepath):
            with open(filepath) as f:
                lines = f.readlines()

            state_outside = "outside"
            state_inside = "inside"
            messagedef = ""
            state = state_outside
            docco = None
            for line in lines:
                if messagedef:
                    messagedef = messagedef + line
                    if "}" in line or ";" in line:
                        self.parse_messagedef(messagedef)
                        messagedef = ""
                if state == state_outside:
                    messagedef = self.search_messagedef_start(line, messagedef)

                    u = parse.re_names_define.search(line)
                    if u is not None:
                        self.msg_names_list[u.group(1)] = u.group(2)
                    u = parse.re_fmt_define.search(line)
                    if u is not None:
                        self.msg_fmts_list[u.group(1)] = u.group(2)
                    u = parse.re_units_define.search(line)
                    if u is not None:
                        self.msg_units_list[u.group(1)] = u.group(2)
                    u = parse.re_mults_define.search(line)
                    if u is not None:
                        self.msg_mults_list[u.group(1)] = u.group(2)

                    m = parse.re_loggermessage.search(line)
                    if m is None:
                        continue
                    name = m.group(1)
                    if "," in name:
                        name = name.split(",")
                    state = state_inside
                    docco = parse.LoggerDocco.Docco(name)
                elif state == state_inside:
                    if not parse.re_commentline.match(line):
                        state = state_outside
                        if docco.vehicles is None or self.vehicle in docco.vehicles:
                            self.finalise_docco(docco)
                        messagedef = self.search_messagedef_start(line)
                        continue
                    m = parse.re_loggermessage.search(line)
                    if m is not None:
                        name = m.group(1)
                        if "," in name:
                            name = name.split(",")
                        docco.add_name(name)
                        continue
                    m = parse.re_description.match(line)
                    if m is not None:
                        docco.set_description(m.group(1))
                        continue
                    m = parse.re_url.match(line)
                    if m is not None:
                        docco.set_url(m.group(1))
                        continue
                    m = parse.re_field.match(line)
                    if m is not None:
                        docco.set_field_description(m.group(1), m.group(2))
                        continue
                    m = parse.re_fieldbits.match(line)
                    if m is not None:
                        docco.set_field_bits(m.group(1), m.group(2))
                        continue
                    m = parse.re_fieldbitmaskenum.match(line)
                    if m is not None:
                        docco.set_fieldbitmaskenum(m.group(1), m.group(2))
                        continue
                    m = parse.re_fieldvalueenum.match(line)
                    if m is not None:
                        docco.set_fieldvalueenum(m.group(1), m.group(2))
                        continue
                    m = parse.re_vehicles.match(line)
                    if m is not None:
                        docco.set_vehicles([x.strip() for x in m.group(1).split(',')])
                        continue
                    # Plain comment line inside or trailing a @LoggerMessage block: ignore safely
                    continue

        def emit_output(self):
            for docco in self.doccos:
                for field in list(docco.fields.keys()):
                    if docco.get_field_description(field) is None:
                        docco.fields[field]["description"] = "(no description in source)"
            super().emit_output()

    # Force UTF-8 for Python file reads on Windows inside parse/enum_parse
    import builtins
    orig_open = builtins.open

    def utf8_open(file, mode="r", *args, **kwargs):
        if "b" not in mode and "encoding" not in kwargs:
            kwargs["encoding"] = "utf-8"
            kwargs["errors"] = "replace"
        return orig_open(file, mode, *args, **kwargs)

    builtins.open = utf8_open
    try:
        ld = SafeLoggerDocco(vehicle)
        ld.run()
    finally:
        builtins.open = orig_open

    doccos = captured.get("doccos", [])
    enumerations = captured.get("enumerations", {})

    # Extract resolved raw format strings (including *_FMT macro references)
    raw_formats: dict[str, str] = {}
    for k, v in ld.msg_fmts_list.items():
        if not isinstance(v, str):
            continue
        if "FMT" in v and v in ld.msg_fmts_list and isinstance(ld.msg_fmts_list[v], str):
            raw_formats[k] = ld.msg_fmts_list[v]
        else:
            raw_formats[k] = v

    return doccos, enumerations, raw_formats, parse.topdir


def guess_topics(msg_name: str) -> list[str]:
    hits = [t for t, names in TOPIC_HINTS.items() if msg_name in names]
    if hits:
        return hits
    # Heuristic fallbacks
    if msg_name.startswith(("XKF", "NKF", "XK")):
        return ["03_ekf_nav"]
    if msg_name.startswith(("PID", "PSC")):
        return ["05_attitude_rate_pid"]
    if msg_name.startswith(("IMU", "ACC", "GYR", "FTN", "ISB")):
        return ["02_imu_vibe_fft"]
    if msg_name.startswith(("GPS", "GPA", "UBX", "MAG", "BAR")):
        return ["04_sensors_gps_mag"]
    if msg_name.startswith(("CAN", "ESC", "RC", "BAT", "BCL")):
        return ["06_power_rc_esc_can"]
    return []


def determine_split_info(msg_name: str, fields_order: list[str]) -> tuple[bool, str | None]:
    if msg_name in SPLIT_EXCLUDED_MSGS:
        return False, None
    if len(fields_order) > 1 and fields_order[1] in SPLIT_INSTANCE_HEADERS:
        return True, fields_order[1]
    return False, None


def db_note_for_format(fmt_char: str) -> str:
    if not fmt_char:
        return "-"
    if fmt_char in {"c", "C", "e", "E"}:
        return "DB/CSV 已自动 `/100.0`，勿再除 100"
    if fmt_char == "L":
        return "保持 raw `int32` (`deg * 1e7`)"
    if fmt_char == "a":
        return "`.db` 展开为 32 列；PyTool 可按基名读 `(n, 32)`"
    return "-"


def md_escape(text: str) -> str:
    if text is None:
        return ""
    return text.replace("|", "\\|").replace("\r\n", " ").replace("\n", " ").strip()


def extract_existing_manual_notes(md_path: Path) -> str | None:
    if not md_path.exists():
        return None
    content = md_path.read_text(encoding="utf-8", errors="replace")
    m = re.search(
        r"<!-- MANUAL-NOTES:START -->\s*(.*?)\s*<!-- MANUAL-NOTES:END -->",
        content,
        re.DOTALL,
    )
    if m:
        body = m.group(1).strip()
        if body:
            return body
    return None


def render_table_md(
    docco: Any,
    enumerations: dict[str, Any],
    raw_fmt: str,
    existing_manual: str | None,
) -> tuple[str, dict[str, Any]]:
    name = docco.name
    fields_order = list(docco.fields_order)
    is_split, split_col = determine_split_info(name, fields_order)

    if is_split:
        title_badge = f"可拆实例表（`{name}0`, `{name}1`, ...｜拆分键: `{split_col}`）"
        split_desc = (
            f"开启 `table_split` 时，ArduPilotLog 按第 2 列 `{split_col}` 的值拆分为 `{name}0`、`{name}1` 等独立表；"
            f"关闭 `table_split` 时表名为 `{name}`。"
        )
    else:
        has_trailing_digit = bool(name and name[-1].isdigit())
        extra = "（末尾数字是表名本身，不是实例号）" if has_trailing_digit else ""
        title_badge = f"固定表名（不拆分{extra}）"
        split_desc = f"无论是否开启 `table_split`，表名均固定为 `{name}`，不会再按第 2 列拆分。"

    topics = guess_topics(name)
    topic_links = ", ".join(f"[{TOPIC_TITLES[t]}](../topics/{t}.md)" for t in topics) or "通用 / 未归类（按需查阅）"

    lines: list[str] = [
        f"# {name} · {title_badge}",
        "",
        "<!-- AUTO-GENERATED:START -->",
        f"- **ArduPilot 源码消息名**: `{name}`",
        f"- **ArduPilotLog 表名规则**: {split_desc}",
        f"- **源码说明**: {md_escape(docco.description or '')}",
        f"- **所属专题**: {topic_links}",
    ]
    if getattr(docco, "url", None):
        lines.append(f"- **官方文档**: {docco.url}")
    lines.append("")
    lines.append("## 字段定义（来自 ArduPilot 源码）")
    lines.append("")
    lines.append("| 字段名 | 原始 Format | 单位 | DB/CSV 缩放注意 | 源码说明 |")
    lines.append("| :--- | :--- | :--- | :--- | :--- |")

    enum_sections: list[str] = []
    field_records = []

    for idx, fname in enumerate(fields_order):
        fdata = docco.fields.get(fname, {})
        fdesc = md_escape(fdata.get("description", ""))
        funits = md_escape(fdata.get("units", ""))
        ftype = md_escape(fdata.get("fmt", ""))
        fmt_char = raw_fmt[idx] if idx < len(raw_fmt) else ""
        if not fmt_char and ftype:
            # Reverse lookup best-effort if raw_fmt wasn't captured
            for ch, lbl in FORMAT_LABELS.items():
                if lbl == ftype:
                    fmt_char = ch
                    break
        fmt_display = f"`{fmt_char}` ({ftype})" if fmt_char and ftype else (f"`{fmt_char}`" if fmt_char else (ftype or "-"))
        db_note = db_note_for_format(fmt_char)

        enum_ref = ""
        enum_key = None
        enum_kind = None
        if "bitmaskenum" in fdata:
            enum_key = fdata["bitmaskenum"]
            enum_kind = "Bitmask"
        elif "valueenum" in fdata:
            enum_key = fdata["valueenum"]
            enum_kind = "Enum"

        if enum_key and enum_key in enumerations:
            enum_obj = enumerations[enum_key]
            enum_ref = f" `[{enum_kind}: {enum_key}]`"
            sec = [f"### `{fname}` ({enum_kind}: `{enum_key}`)", "", "| 值 | 名称 | 说明 |", "| :--- | :--- | :--- |"]
            for entry in enum_obj.entries:
                edesc = md_escape(getattr(entry, "comment", "") or "")
                sec.append(f"| `{entry.value}` | `{entry.name}` | {edesc} |")
            sec.append("")
            enum_sections.extend(sec)

        lines.append(f"| `{fname}` | {fmt_display} | {funits or '-'} | {db_note} | {fdesc}{enum_ref} |")
        field_records.append({
            "name": fname,
            "fmt_char": fmt_char,
            "type": ftype,
            "units": fdata.get("units", ""),
            "description": fdata.get("description", ""),
        })

    lines.append("")
    if enum_sections:
        lines.append("## 枚举与位掩码定义")
        lines.append("")
        lines.extend(enum_sections)

    lines.append("<!-- AUTO-GENERATED:END -->")
    lines.append("")
    lines.append("<!-- MANUAL-NOTES:START -->")
    if existing_manual:
        lines.append(existing_manual)
    else:
        lines.append("## 中文判读要点与补充笔记")
        lines.append("")
        lines.append("（待补充：可在此记录该表的工程判读阈值、常见误区与跨表关联；同步脚本重跑时会保留本区块。）")
    lines.append("<!-- MANUAL-NOTES:END -->")
    lines.append("")

    meta = {
        "name": name,
        "split": is_split,
        "split_key": split_col,
        "description": docco.description or "",
        "topics": topics,
        "fields": field_records,
    }
    return "\n".join(lines), meta


def main() -> int:
    parser = argparse.ArgumentParser(description="Sync ArduPilot logger metadata into Skill table docs.")
    parser.add_argument("--ardupilot-dir", default=r"D:\github\ardupilot", help="Path to local ArduPilot repository")
    parser.add_argument("--vehicle", default="Copter", help="Vehicle type (default: Copter)")
    parser.add_argument("--out-dir", default=None, help="Output skill root dir (defaults to parent of scripts/)")
    args = parser.parse_args()

    ardupilot_dir = Path(args.ardupilot_dir).resolve()
    skill_dir = Path(args.out_dir).resolve() if args.out_dir else Path(__file__).resolve().parent.parent
    tables_dir = skill_dir / "references" / "tables"
    generated_dir = skill_dir / "references" / "generated"
    tables_dir.mkdir(parents=True, exist_ok=True)
    generated_dir.mkdir(parents=True, exist_ok=True)

    doccos, enumerations, raw_formats, _ = load_ardupilot_metadata(ardupilot_dir, args.vehicle)

    # Deduplicate by message name keeping the latest definition if duplicated
    by_name: dict[str, Any] = {}
    for d in doccos:
        if isinstance(d.name, str):
            by_name[d.name] = d

    index_rows: list[dict[str, Any]] = []
    split_map: dict[str, dict[str, Any]] = {}

    for name in sorted(by_name.keys()):
        docco = by_name[name]
        md_path = tables_dir / f"{name}.md"
        existing_manual = extract_existing_manual_notes(md_path)
        raw_fmt = raw_formats.get(name, "")
        md_text, meta = render_table_md(docco, enumerations, raw_fmt, existing_manual)
        md_path.write_text(md_text, encoding="utf-8")
        index_rows.append(meta)
        if meta["split"]:
            split_map[name] = {
                "split_key": meta["split_key"],
                "pattern": f"{name}<{meta['split_key']}>",
            }

    # Write machine-readable split/index JSON
    summary_json = {
        "vehicle": args.vehicle,
        "ardupilot_dir": str(ardupilot_dir),
        "table_count": len(index_rows),
        "split_tables": split_map,
        "tables": index_rows,
    }
    (generated_dir / f"tables_{args.vehicle.lower()}.json").write_text(
        json.dumps(summary_json, indent=2, ensure_ascii=False) + "\n",
        encoding="utf-8",
    )

    # Write human/AI-readable INDEX.md with explicit split markings on every table name
    idx_lines = [
        f"# ArduPilot ({args.vehicle}) 全量日志表索引（共 {len(index_rows)} 张）",
        "",
        "本索引由 `scripts/sync_from_ardupilot.py` 自动从 `D:\\github\\ardupilot` 源码提取生成。",
        "",
        "## 表名与 `table_split` 映射总览",
        "",
        "- **可拆实例表**：在 `ArduPilotLog` 开启 `table_split` 后，库内表名会变成 `<基名><实例号>`（如 `BARO0`、`XKF10`），**查询单表文档时请去掉末尾实例号找 `<基名>.md`**。",
        "- **固定表名**：即使表名末尾带数字（如 `RCI2`、`AHR2`、`BCL2`、`IMU2`），也**不会再拆**，直接读同名文档即可。",
        "",
        "| 源码表名 | ArduPilotLog 表名形态 | 拆分键 | 所属专题 | 说明 |",
        "| :--- | :--- | :--- | :--- | :--- |",
    ]
    for row in index_rows:
        tname = row["name"]
        if row["split"]:
            shape = f"**可拆**: `{tname}0`, `{tname}1`, ..."
            skey = f"`{row['split_key']}`"
        else:
            shape = f"固定: `{tname}`"
            skey = "-"
        tlinks = ", ".join(f"`{t}`" for t in row["topics"]) or "-"
        desc = md_escape(row["description"])
        idx_lines.append(f"| [{tname}](./{tname}.md) | {shape} | {skey} | {tlinks} | {desc} |")

    idx_lines.append("")
    (tables_dir / "INDEX.md").write_text("\n".join(idx_lines), encoding="utf-8")

    print(f"Synced {len(index_rows)} tables ({len(split_map)} split-instantiable) into {tables_dir}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
