"""Check what samp.dll is built with, and explain a samp.dll that is not identical.

    python -I tools/parity/check.py tools BUILD_DIR
    python -I tools/parity/check.py dll BUILD_DIR

"tools" compares every compiler, SDK and library file the build reads with the
ones that gave the official samp.dll, and exits with 1 when one is missing.
"dll" compares BUILD_DIR/src/client/samp.dll with the official file block by
block and names the functions and data that differ (from samp.map). It exits
with 0 only when the file is identical.

expected.json holds checksums only: of the tool files, and of every 256-byte
block of the official samp.dll.
"""
import bisect
import hashlib
import json
import re
import struct
import sys
from pathlib import Path

EXPECTED = json.loads(Path(__file__).with_name("expected.json").read_text("ascii"))
SHOWN = 15


def cache(build):
    """The folders CMake was configured with."""
    values = {}
    for line in (build / "CMakeCache.txt").read_text("utf-8", "replace").splitlines():
        match = re.match(r"([\w-]+):\w+=(.*)", line)
        if match:
            values[match.group(1)] = match.group(2)
    sdk = values["SAMP_WINSDK_INCLUDE"].replace("\\", "/").rstrip("/")
    return {
        "vs2003": Path(values["SAMP_VC71_DIR"]),
        "dxsdk": Path(values["SAMP_DXSDK_DIR"]),
        "winsdk": Path(sdk),
        "winsdk-lib": Path(sdk.replace("/Include/", "/Lib/")),
    }


def version(path):
    """The file version of an .exe or .dll, as in its Properties window."""
    data = path.read_bytes()
    at = data.find(b"\xbd\x04\xef\xfe")
    if at < 0:
        return "no version"
    high, low = struct.unpack_from("<II", data, at + 8)
    return f"{high >> 16}.{high & 0xffff}.{low >> 16}.{low & 0xffff}"


def check_tools(build):
    """(missing, different) lists of lines about the tool files."""
    folders = cache(build)
    missing, different = [], []
    sdk = folders["winsdk"].name
    if sdk != EXPECTED["winsdk"]:
        different.append(f"Windows SDK {sdk} is used, not {EXPECTED['winsdk']}")
    for name, hashes in EXPECTED["tools"].items():
        folder, _, rest = name.partition("/")
        path = folders[folder] / rest
        if not path.is_file():
            missing.append(str(path))
        elif hashlib.sha256(path.read_bytes()).hexdigest()[:16] not in hashes:
            note = ""
            if path.suffix in (".exe", ".dll"):
                note = f" (version {version(path)}, tested with {EXPECTED['compilers']})"
            different.append(f"{path}{note}")
    return missing, different


def show(title, lines):
    print(title)
    for line in lines[:SHOWN]:
        print(f"  {line}")
    if len(lines) > SHOWN:
        print(f"  ... and {len(lines) - SHOWN} more")


def tools(build):
    missing, different = check_tools(build)
    if missing:
        show('These files are missing. See README.md, "Requirements":', missing)
        return 1
    if different:
        show("WARNING: these files are not the tested ones, so samp.dll may not be identical:", different)
        print()
    else:
        print(f"All {len(EXPECTED['tools'])} compiler and SDK files are the tested ones.")
    return 0


def sections(data):
    pe, = struct.unpack_from("<I", data, 0x3C)
    count, = struct.unpack_from("<H", data, pe + 6)
    optional, = struct.unpack_from("<H", data, pe + 20)
    for i in range(count):
        entry = pe + 24 + optional + 40 * i
        address, size, offset = struct.unpack_from("<III", data, entry + 12)
        yield data[entry:entry + 8].rstrip(b"\0").decode("latin1"), address, size, offset


def symbols(build, base):
    """(address, name, object) of everything in samp.map, by address."""
    text = (build / "src/client/samp.map").read_text("latin1")
    found = re.findall(r"^ [0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s(?:[ \w]{3})\s(\S+)\s*$", text, re.M)
    return sorted((int(address, 16) - base, name, unit) for name, address, unit in found)


def dll(build):
    data = (build / "src/client/samp.dll").read_bytes()
    if hashlib.sha256(data).hexdigest() == EXPECTED["sha256"]:
        print("samp.dll is identical to the official file.")
        return 0

    print("What is different:")
    if len(data) != EXPECTED["size"]:
        print(f"  The size: {len(data):,} bytes, the official file has {EXPECTED['size']:,}.")
    size, width = EXPECTED["block"], EXPECTED["digits"]
    official = [EXPECTED["blocks"][i:i + width] for i in range(0, len(EXPECTED["blocks"]), width)]
    bad = [i * size for i in range(len(official))
           if hashlib.sha256(data[i * size:(i + 1) * size]).hexdigest()[:width] != official[i]]
    print(f"  {len(bad)} of {len(official)} blocks of {size} bytes.")

    pe, = struct.unpack_from("<I", data, 0x3C)
    base, = struct.unpack_from("<I", data, pe + 24 + 28)
    table = symbols(build, base)
    addresses = [entry[0] for entry in table]
    names, imports_only = [], True
    layout = list(sections(data))
    import_at, = struct.unpack_from("<I", data, pe + 24 + 96 + 8)
    for name, address, length, offset in layout:
        blocks = [b for b in bad if offset <= b < offset + length]
        if blocks:
            print(f"  {name}: {len(blocks)} blocks, the first at file offset 0x{blocks[0]:x}")
        for block in blocks:
            start = block - offset + address
            if name == ".rdata" and start + size > import_at:
                continue
            imports_only = False
            first = max(bisect.bisect_right(addresses, start) - 1, 0)
            for at, symbol, unit in table[first:bisect.bisect_left(addresses, start + size)]:
                line = f"{symbol}  ({unit})"
                if line not in names[-40:]:
                    names.append(line)
    if names:
        show("  Functions and data in or next to those blocks, in file order:", names)

    print()
    print("Why:")
    missing, different = check_tools(build)
    if missing or different:
        show("  These files are not the tested ones, which is the likely cause:", missing + different)
    elif imports_only:
        print("  Only the import tables differ: an import library is not the generated one.")
    else:
        print("  All compiler and SDK files are the tested ones, so this is not known yet.")
        print("  Delete the build folder and build again. If it stays, open an issue with this output.")
    return 2


if __name__ == "__main__":
    if len(sys.argv) != 3 or sys.argv[1] not in ("tools", "dll"):
        sys.exit(__doc__)
    sys.exit({"tools": tools, "dll": dll}[sys.argv[1]](Path(sys.argv[2])))
