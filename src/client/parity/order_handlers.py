#!/usr/bin/env python3
"""order_handlers.py OBJECT... - puts exception handlers in the order samp.dll has them.

The linker's /ORDER places functions, but not the exception handling code and
tables that belong to them: those follow the order of the sections in the
object. Each line of src/client/parity/handler_order.lst names two functions;
the first one's sections are moved in front of the second one's (the code
sections go along, as a handler has to follow its function in the object).
Only the section numbering changes, and the time stamp stays, so Ninja doesn't
rebuild the object.
"""
import os
import struct
import sys
from pathlib import Path

LIST = Path(__file__).resolve().parents[1] / "parity/handler_order.lst"
STATIC, ASSOCIATIVE = 3, 5
HEADER, SECTION, SYMBOL = 20, 40, 18


def main() -> int:
    pairs = [tuple(line.encode("latin1").split()) for line in LIST.read_text("latin1").splitlines()
             if line.strip() and not line.startswith("#")]
    for path in sys.argv[1:]:
        data = bytearray(Path(path).read_bytes())
        section_count, = struct.unpack_from("<H", data, 2)
        table, count = struct.unpack_from("<II", data, 8)
        strings = table + count * SYMBOL
        homes, parents, symbols = {}, {}, []
        index = 0
        while index < count:
            entry = table + index * SYMBOL
            section, = struct.unpack_from("<h", data, entry + 12)
            auxiliary = data[entry + 17]
            definition = auxiliary and data[entry + 16] == STATIC and data[entry] == ord(".")
            symbols.append((entry, section, definition))
            if data[entry:entry + 4] == b"\0\0\0\0" and section > 0:
                start = strings + struct.unpack_from("<I", data, entry + 4)[0]
                homes.setdefault(bytes(data[start:data.index(b"\0", start)]), section)
            elif definition and data[entry + SYMBOL + 14] == ASSOCIATIVE:
                parents[section] = struct.unpack_from("<H", data, entry + SYMBOL + 12)[0]
            index += 1 + auxiliary

        order = list(range(1, section_count + 1))
        for function, successor in pairs:
            if function not in homes or successor not in homes:
                continue
            home, target = homes[function], homes[successor]
            moved = [s for s in order if s == home or parents.get(s) == home]
            after = [s for s in order if s == target or parents.get(s) == target]
            if order.index(moved[0]) > order.index(after[0]):
                order = [s for s in order if s not in moved]
                place = order.index(after[0])
                order[place:place] = moved
        if order == sorted(order):
            continue

        number = {old: new for new, old in enumerate(order, 1)}
        optional, = struct.unpack_from("<H", data, 16)
        first = HEADER + optional
        headers = [bytes(data[first + (s - 1) * SECTION:first + s * SECTION]) for s in order]
        data[first:first + section_count * SECTION] = b"".join(headers)
        for entry, section, definition in symbols:
            if section > 0:
                struct.pack_into("<h", data, entry + 12, number[section])
            if definition and data[entry + SYMBOL + 14] == ASSOCIATIVE:
                parent, = struct.unpack_from("<H", data, entry + SYMBOL + 12)
                struct.pack_into("<H", data, entry + SYMBOL + 12, number[parent])
        times = os.stat(path)
        Path(path).write_bytes(data)
        os.utime(path, ns=(times.st_atime_ns, times.st_mtime_ns))
    return 0


if __name__ == "__main__":
    sys.exit(main())
