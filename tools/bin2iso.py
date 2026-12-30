"""Turns a raw MODE1/2352 track (.bin) into a plain .iso and checks every sector header.
Usage: python tools/bin2iso.py <track.bin> <out.iso>"""
import sys

SYNC = b'\0' + b'\xff' * 10 + b'\0'
bad = n = 0
with open(sys.argv[1], 'rb') as src, open(sys.argv[2], 'wb') as dst:
    while block := src.read(2352 * 4096):
        for i in range(0, len(block), 2352):
            s = block[i:i + 2352]
            if len(s) != 2352 or s[:12] != SYNC or s[15] != 1:
                bad += 1
            dst.write(s[16:2064])
            n += 1
print(n, 'sectors,', bad, 'not plain MODE1')
