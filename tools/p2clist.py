#!/usr/bin/env python3
"""Rewrite a pas2c `base -l2` listing with Russian mnemonics, for comparing
its code with СИ's autocode listing.

  tools/p2clist.py LISTING > OUT

Object-code lines hold instruction halves as Madlen fields: `MM OOO AAAA`
(format 1) or `MM OO AAAAA` (format 2). Each half becomes `M op addr`
with M omitted when 0; source lines are copied unchanged.
"""
import re
import sys

F1 = {0o000: "ЗП", 0o001: "ЗПМ", 0o002: "РЕГ", 0o003: "СЧМ", 0o004: "СЛ", 0o005: "ВЧ",
      0o006: "ВЧОБ", 0o007: "ВЧАБ", 0o010: "СЧ", 0o011: "И", 0o012: "НТЖ", 0o013: "СЛЦ",
      0o014: "ЗНАК", 0o015: "ИЛИ", 0o016: "ДЕЛ", 0o017: "УМН", 0o020: "СБР", 0o021: "РЗБ",
      0o022: "ЧЕД", 0o023: "НЕД", 0o024: "СЛП", 0o025: "ВЧП", 0o026: "СД", 0o027: "РЖ",
      0o030: "СЧРЖ", 0o031: "СЧМР", 0o032: "Э32", 0o033: "УВВ", 0o034: "СЛПА", 0o035: "ВЧПА",
      0o036: "СДА", 0o037: "РЖА", 0o040: "УИ", 0o041: "УИМ", 0o042: "СЧИ", 0o043: "СЧИМ",
      0o044: "УИИ", 0o045: "СЛИ"}
F2 = {0o20: "Э20", 0o21: "Э21", 0o22: "МОДА", 0o23: "МОД", 0o24: "УИА", 0o25: "СЛИА",
      0o26: "ПО", 0o27: "ПЕ", 0o30: "ПБ", 0o31: "ПВ", 0o32: "ВЫПР", 0o33: "СТОП",
      0o34: "ПИО", 0o35: "ПИНО", 0o36: "Э36", 0o37: "ЦИКЛ"}
HALF = re.compile(r"(\d\d) (\d\d\d) (\d\d\d\d)|(\d\d) (\d\d) (\d\d\d\d\d)")


def half(m):
    if m.group(1):
        reg, op, a = int(m.group(1), 8), int(m.group(2), 8), m.group(3)
        name = F1.get(op & 0o77, f"Э{op & 0o77:o}") if (op & 0o77) < 0o50 else f"Э{op & 0o77:o}"
        if op & 0o100:            # S: +070000
            a = f"{0o70000 + int(a, 8):o}"
    else:
        reg, op, a = int(m.group(4), 8), int(m.group(5), 8), m.group(6)
        name = F2.get(op, f"?{op:o}")
    a = a.lstrip("0") or ""
    return f"{format(reg, 'o') if reg else '':>2} {name:<5}{a}"


for line in open(sys.argv[1], encoding="utf-8", errors="replace"):
    line = line.rstrip("\n")
    if re.fullmatch(r"(\s*(\d\d \d\d\d \d\d\d\d|\d\d \d\d \d\d\d\d\d)){2,}\s*", line):
        print("      " + " | ".join(half(m) for m in HALF.finditer(line)))
    else:
        print(line)
