"""Prints decompiled functions. Usage: python tools/fn.py <address or text>...
An address gives the function that starts there; any other text lists the functions whose code contains it."""
import pathlib
import re
import sys

src = (pathlib.Path(__file__).parent.parent / 'decomp/spag/all.c').read_text(encoding='utf-8', errors='replace')
parts = re.split(r'(?m)^(?=// ?[-=]* ?\S*[0-9a-fA-F]{8})', src)
for want in sys.argv[1:]:
    if re.fullmatch(r'(0x)?[0-9a-fA-F]{6,8}', want):
        key = want.lower().removeprefix('0x').zfill(8)
        for p in parts:
            if key in p.split('\n', 1)[0].lower():
                print(p)
    else:
        for p in parts:
            if want in p:
                print(p.split('\n', 1)[0], '|', next(l.strip() for l in p.splitlines() if want in l)[:150])
