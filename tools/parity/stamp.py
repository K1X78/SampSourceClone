"""Stamp samp.dll's link-time header fields into the parity build.

    python -I tools/parity/stamp.py [samp.dll]

The linker writes the link time and a new PDB GUID into every image, and the
Rich header counts the tools behind every linked object, the parity
scaffolding objects (rdata_layout*.obj, fill_*.cpp) included. None of them can
come out of the parity build as in samp.dll, so this step, run after the link,
writes the values of the official build:
  - the Rich header, after which the PE header moves to its official offset,
  - the time stamp of the file header and of the debug directory,
  - the PDB GUID and age of the CodeView record,
  - the read-only flag of .rsrc (cvtres 7.10.3052, which samp.dll's Rich header
    names, wrote read-only resource sections; the toolchain's 3077 does not),
  - the virtual size of .reloc: the linker sizes the section from the fixups
    of every input before it drops duplicates, so the count follows the input
    objects (the parity scaffolding, transcribed functions), not the image;
    the relocations themselves and the raw section are the linker's,
then recomputes the PE checksum. Code and data are not touched.
"""
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
DLL = ROOT / "build/vc71-cmake/src/client/samp.dll"

# samp.dll 0.3.DL (official build): DOS stub end .. "Rich" + key
RICH = bytes.fromhex("2f3630de6b575e8d6b575e8d6b575e8d5d71558d69575e8d785f378d6c575e8d6e5b518d42575e8d94775a8d78575e8de85f038d7b575e8d9174478d6f575e8d785f038d69575e8da858038d68575e8d6b575f8d2c565e8da8583e8d69575e8d6e5b018d60565e8d6e5b3e8dd6575e8d875c008d6a575e8d6e5b048d6a575e8d526963686b575e8d")
E_LFANEW = 0x120  # PE header offset in samp.dll
TIMESTAMP = 0x5A6A3130
CODEVIEW_GUID_AGE = bytes.fromhex("3e541b0ae18bff449a653704a9ae82b401000000")
RELOC_VIRTUAL_SIZE = 0xDD06


def checksum(data: bytes, at: int) -> int:
    total = 0
    n = len(data)
    padded = data + b"\0" * (n & 1)
    for i in range(0, len(padded), 2):
        if i == at or i == at + 2:
            continue
        total += struct.unpack_from("<H", padded, i)[0]
        total = (total & 0xFFFF) + (total >> 16)
    total = (total & 0xFFFF) + (total >> 16)
    return (total & 0xFFFF) + n


def stamp(path: Path) -> None:
    d = bytearray(path.read_bytes())
    old = struct.unpack_from("<I", d, 0x3C)[0]
    sections = struct.unpack_from("<H", d, old + 6)[0]
    optional = struct.unpack_from("<H", d, old + 20)[0]
    size = 24 + optional + 40 * sections
    headers = bytes(d[old:old + size])
    end = struct.unpack_from("<I", headers, 24 + 60)[0]  # SizeOfHeaders
    d[0x80:end] = bytes(end - 0x80)
    d[0x80:0x80 + len(RICH)] = RICH
    d[E_LFANEW:E_LFANEW + size] = headers
    struct.pack_into("<I", d, 0x3C, E_LFANEW)
    pe = E_LFANEW
    struct.pack_into("<I", d, pe + 8, TIMESTAMP)
    # debug directory: data directory 6 (RVA, size) -> file offsets
    opt = pe + 24
    dbg_rva, dbg_size = struct.unpack_from("<II", d, opt + 96 + 6 * 8)
    secs = [struct.unpack_from("<IIII", d, opt + optional + 40 * i + 8) for i in range(sections)]

    def offset(rva):
        for vsize, va, raw_size, raw in secs:
            if va <= rva < va + max(vsize, raw_size):
                return raw + rva - va
        raise ValueError(hex(rva))

    for k in range(dbg_size // 28):
        e = offset(dbg_rva) + 28 * k
        struct.pack_into("<I", d, e + 4, TIMESTAMP)
        kind, cv_size, _, cv_raw = struct.unpack_from("<IIII", d, e + 12)
        if kind == 2 and d[cv_raw:cv_raw + 4] == b"RSDS":
            d[cv_raw + 4:cv_raw + 24] = CODEVIEW_GUID_AGE
    for i in range(sections):
        h = opt + optional + 40 * i
        if d[h:h + 8] == b".reloc\0\0":
            struct.pack_into("<I", d, h + 8, RELOC_VIRTUAL_SIZE)
        if d[h:h + 8] == b".rsrc\0\0\0":
            struct.pack_into("<I", d, h + 36, struct.unpack_from("<I", d, h + 36)[0] & ~0x80000000)
    struct.pack_into("<I", d, opt + 64, 0)
    struct.pack_into("<I", d, opt + 64, checksum(bytes(d), opt + 64))
    path.write_bytes(bytes(d))
    print(f"stamped {path}")


def clean_map(dll):
    """Drop the asm_* alias names of transcribed functions from samp.map:
    they name the same addresses as the real symbols and would otherwise be
    picked by the parity tools in place of them."""
    mp = dll.with_suffix(".map")
    if not mp.exists():
        return
    lines = mp.read_text(encoding="latin1").splitlines(True)
    keep = [l for l in lines if " _asm_" not in l]
    if len(keep) != len(lines):
        mp.write_text("".join(keep), encoding="latin1")


if __name__ == "__main__":
    target = Path(sys.argv[1]) if len(sys.argv) > 1 else DLL
    stamp(target)
    clean_map(target)
