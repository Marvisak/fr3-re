"""Raw 2352-byte sector image -> 2048-byte ISO. Mode read per sector (byte 15): mode1 data at 16, mode2 form1 at 24.
Usage: python tools/bin2iso.py <in.bin/.mdf> <out.iso>"""
import sys

with open(sys.argv[1], 'rb') as f, open(sys.argv[2], 'wb') as o:
    while s := f.read(2352):
        o.write(s[16:2064] if s[15] == 1 else s[24:2072])
