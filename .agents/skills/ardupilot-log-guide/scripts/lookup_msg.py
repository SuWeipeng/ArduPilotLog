#!/usr/bin/env python3
"""
Look up any ArduCopter log table (including ArduPilotLog split table names
such as BARO0, XKF10, VIBE1) and print its markdown documentation + split rule.

Resolution order:
1. Map ArduPilotLog split table name -> source base name (e.g. XKF10 -> XKF1,
   while keeping fixed numbered names like RCI2 -> RCI2).
2. Read `references/tables/<BASE>.md` if materialized.
3. Otherwise parse directly from `D:\\github\\ardupilot` on the fly so all 325+
   tables are always queryable even before full materialization.
"""

from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path


def resolve_base_name(table_name: str, known_tables: dict[str, tuple[bool, str | None]]) -> tuple[str, str | None]:
    """Return (base_name, instance_suffix_or_none)."""
    if table_name in known_tables:
        return table_name, None
    m = re.match(r"^([A-Za-z0-9_]+?)(\d+)$", table_name)
    if m:
        # Try longest prefix first (important for XKF10 -> XKF1 + 0 vs XKF + 10)
        for cut in range(len(table_name) - 1, 0, -1):
            prefix = table_name[:cut]
            suffix = table_name[cut:]
            if suffix.isdigit() and prefix in known_tables and known_tables[prefix][0]:
                return prefix, suffix
    return table_name, None


def main() -> int:
    parser = argparse.ArgumentParser(description="Look up an ArduPilot log table definition.")
    parser.add_argument("table", help="Table name (e.g. ATT, BARO0, XKF10, L1C)")
    parser.add_argument("--ardupilot-dir", default=r"D:\github\ardupilot", help="Local ArduPilot repository path")
    parser.add_argument("--vehicle", default="Copter", help="Vehicle type (default: Copter)")
    args = parser.parse_args()

    skill_dir = Path(__file__).resolve().parent.parent
    tables_dir = skill_dir / "references" / "tables"

    sys.path.insert(0, str(Path(__file__).resolve().parent))
    import sync_from_ardupilot as sync_mod  # type: ignore

    doccos, enumerations, raw_formats, _ = sync_mod.load_ardupilot_metadata(
        Path(args.ardupilot_dir).resolve(), args.vehicle
    )
    by_name = {d.name: d for d in doccos if isinstance(d.name, str)}
    known = {
        name: sync_mod.determine_split_info(name, list(d.fields_order))
        for name, d in by_name.items()
    }

    base_name, inst = resolve_base_name(args.table.strip(), known)
    if base_name not in by_name:
        # Case-insensitive fallback
        ci = {k.upper(): k for k in by_name}
        if base_name.upper() in ci:
            base_name = ci[base_name.upper()]
        else:
            print(f"Table '{args.table}' not found in ArduPilot ({args.vehicle}) logger metadata.", file=sys.stderr)
            return 1

    if inst is not None:
        print(f"[映射] ArduPilotLog 分表 `{args.table}` -> 源码基表 `{base_name}` (实例 `{inst}`)\n")

    local_md = tables_dir / f"{base_name}.md"
    if local_md.exists():
        print(local_md.read_text(encoding="utf-8"))
        return 0

    md_text, _ = sync_mod.render_table_md(
        by_name[base_name], enumerations, raw_formats.get(base_name, ""), None
    )
    print(md_text)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
