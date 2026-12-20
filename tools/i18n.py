#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Translations of Luvarek Theme Creator (1.2.0).

resources/strings.tsv is the source: one English key per row and one column per language.
  python3 tools/i18n.py update   writes resources/translations.json from strings.tsv
  python3 tools/i18n.py check    every interface string has all 11 translations
"""
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TSV = ROOT / "resources" / "strings.tsv"
JSON = ROOT / "resources" / "translations.json"
LITERAL = re.compile(r'"((?:[^"\\]|\\.)*)"')


def read_tsv():
    lines = TSV.read_text(encoding="utf-8").splitlines()
    langs = lines[0].split("|")[1:]
    rows = {}
    for n, line in enumerate(lines[1:], 2):
        cells = line.split("|")
        if len(cells) != len(langs) + 1:
            sys.exit(f"strings.tsv:{n}: {len(cells)} columns, expected {len(langs) + 1}")
        rows[cells[0].replace("\\n", "\n")] = dict(zip(langs, (c.replace("\\n", "\n") for c in cells[1:])))
    return langs, rows


def used_keys():
    keys = set()
    for f in (ROOT / "src").glob("*.cpp"):
        text = f.read_text(encoding="utf-8")
        if f.name == "dockpage.cpp":
            # Labels are passed to small helpers; every literal that is not a saved value is a label.
            for lit in LITERAL.findall(text):
                if lit and not re.fullmatch(r"[a-z0-9_.-]+|Luvarek |[ %pxa-z]+|dockpage\.hpp", lit) and not lit.startswith("Luvarek C") \
                        and not lit.startswith("Luvarek E") and not lit.startswith("Luvarek N"):
                    keys.add(bytes(lit, "utf-8").decode("unicode_escape").encode("latin-1").decode("utf-8"))
        else:
            for lit in re.findall(r'\b(?:tx|page)\("((?:[^"\\]|\\.)*)"\)', text):
                keys.add(lit.replace('\\"', '"'))
            # Labels given to the small widget helpers of main.cpp, which translate them.
            for lit in re.findall(r'\b(?:line|spin|combo|action)\(\w+,"((?:[^"\\]|\\.)*)"', text):
                keys.add(lit.replace('\\"', '"'))
    return keys


def main():
    langs, rows = read_tsv()
    if len(sys.argv) != 2 or sys.argv[1] not in ("update", "check"):
        sys.exit(__doc__)
    if sys.argv[1] == "update":
        data = {lang: {k: v[lang] for k, v in rows.items()} for lang in langs}
        JSON.write_text(json.dumps(data, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
        print(f"{JSON.relative_to(ROOT)}: {len(rows)} strings, {len(langs)} languages")
        return
    problems = []
    for key in sorted(used_keys()):
        if key not in rows:
            problems.append(f"missing: {key!r}")
        else:
            for lang in langs:
                if not rows[key][lang].strip():
                    problems.append(f"empty {lang}: {key!r}")
    stored = json.loads(JSON.read_text(encoding="utf-8"))
    if stored != {lang: {k: v[lang] for k, v in rows.items()} for lang in langs}:
        problems.append("translations.json is out of date: run tools/i18n.py update")
    for p in problems:
        print(p)
    print(f"{len(used_keys())} interface strings, {len(problems)} problems")
    sys.exit(1 if problems else 0)


if __name__ == "__main__":
    main()
