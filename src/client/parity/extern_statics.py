#!/usr/bin/env python3
"""extern_statics.py OBJECT... - lets the linker order place function-local statics.

The 2003 compiler gives every function-local static its own section, but outside
inline functions it marks the symbol as private to the object, and /ORDER only
places external symbols. This marks the ones samp.order names as external, so
the source can keep them as plain local statics. Nothing else in the object
changes, and its time stamp stays, so Ninja doesn't rebuild it.
"""
import os
import re
import struct
import sys
from pathlib import Path

ORDER = Path(__file__).resolve().parents[1] / "samp.order"
EXTERNAL, STATIC = 2, 3


def main() -> int:
    ordered = {line.strip().encode("latin1") for line in ORDER.read_text("latin1").splitlines()
               if re.match(r"\?[\w$]+@\?\w+\?\?", line)}
    for path in sys.argv[1:]:
        data = bytearray(Path(path).read_bytes())
        table, count = struct.unpack_from("<II", data, 8)
        strings = table + count * 18
        index = changed = 0
        while index < count:
            entry = table + index * 18
            if data[entry + 16] == STATIC and data[entry:entry + 4] == b"\0\0\0\0":
                start = strings + struct.unpack_from("<I", data, entry + 4)[0]
                if bytes(data[start:data.index(b"\0", start)]) in ordered:
                    data[entry + 16] = EXTERNAL
                    changed += 1
            index += 1 + data[entry + 17]
        if changed:
            times = os.stat(path)
            Path(path).write_bytes(data)
            os.utime(path, ns=(times.st_atime_ns, times.st_mtime_ns))
    return 0


if __name__ == "__main__":
    sys.exit(main())
