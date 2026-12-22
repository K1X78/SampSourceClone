#!/usr/bin/env python3
"""drop_inlined.py OBJECT... - leaves the unused copies of inlined helpers out of the DLL.

The 2003 compiler writes a stand-alone copy of every helper it inlines, and
samp.dll links with /OPT:NOREF, which keeps them. The helpers named in
src/client/parity/inlined.lst are ours: samp.dll has no copy of them. This marks
their sections for removal at link time. A helper that is still called somewhere
makes the link fail instead of changing the DLL. Time stamps stay, so Ninja
doesn't rebuild the objects.
"""
import os
import struct
import sys
from pathlib import Path

LIST = Path(__file__).resolve().parents[1] / "parity/inlined.lst"
LNK_REMOVE = 0x800
ASSOCIATIVE = 5


def main() -> int:
    names = {line.strip().encode("latin1") for line in LIST.read_text("latin1").splitlines()
             if line.strip() and not line.startswith("#")}
    for path in sys.argv[1:]:
        data = bytearray(Path(path).read_bytes())
        table, count = struct.unpack_from("<II", data, 8)
        strings = table + count * 18
        dropped, associated = set(), {}
        index = 0
        while index < count:
            entry = table + index * 18
            section, = struct.unpack_from("<h", data, entry + 12)
            auxiliary = data[entry + 17]
            if data[entry:entry + 4] == b"\0\0\0\0":
                start = strings + struct.unpack_from("<I", data, entry + 4)[0]
                if section > 0 and bytes(data[start:data.index(b"\0", start)]) in names:
                    dropped.add(section)
            elif auxiliary and data[entry + 16] == 3 and data[entry] == ord(".") and data[entry + 18 + 14] == ASSOCIATIVE:
                associated[section] = struct.unpack_from("<H", data, entry + 18 + 12)[0]
            index += 1 + auxiliary
        dropped |= {section for section, parent in associated.items() if parent in dropped}
        changed = False
        for section in dropped:
            offset = 20 + (section - 1) * 40 + 36
            flags, = struct.unpack_from("<I", data, offset)
            if not flags & LNK_REMOVE:
                struct.pack_into("<I", data, offset, flags | LNK_REMOVE)
                changed = True
        if changed:
            times = os.stat(path)
            Path(path).write_bytes(data)
            os.utime(path, ns=(times.st_atime_ns, times.st_mtime_ns))
    return 0


if __name__ == "__main__":
    sys.exit(main())
