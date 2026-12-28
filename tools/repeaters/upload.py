#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
# Copyright (c) 2026 The RadioFoundry Authors
# Copyright (c) 2026 Michael D. Hopwood Jr. (KE5EUA) (changes)
"""Upload an RLst repeater directory using the existing CPS Fast protocol."""
import argparse
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))
import cps_fast
import rfoundry_debug
from rptlist import ListFile, ListError

SIZE = 0x20000


def upload(link, data):
    directory = ListFile(data)
    if not 64 <= directory.size <= SIZE or len(data) != directory.size:
        raise ValueError("invalid repeater directory length")
    st, raw = link.request(None, cmd=rfoundry_debug.VERSION)
    if st or "REPEATER_LIST" not in rfoundry_debug.parse_kv(raw.decode("ascii", "replace")).get("features", "").split(","):
        raise ValueError("connected firmware does not advertise REPEATER_LIST")
    info = link.info()
    if not info["writable"] or (info["base"], info["end"]) not in ((0, 0x1120000), (0x700000, 0x800000)):
        raise ValueError("unsupported or shortened flash map")
    start = info["end"] - SIZE
    block = cps_fast.BLOCK
    data = data.ljust((len(data) + block - 1) // block * block, b"\xff")
    first = data[:block]
    link.begin(cps_fast.MODE_DIRECT)
    try:
        # Invalidate the old header before writing any records; publish only at the end.
        link.write_block(start, b"\xff" * block)
        for offset in range(block, len(data), block):
            link.write_block(start + offset, data[offset:offset + block])
        link.write_block(start, first)
        link.commit()
    except Exception:
        link.abort()
        raise
    for offset in range(0, len(data), block):
        if link.read_block(start + offset) != data[offset:offset + block]:
            raise ValueError("repeater directory read-back failed")
    return directory.count


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("file", type=pathlib.Path)
    parser.add_argument("--port")
    parser.add_argument("--yes", action="store_true", help="confirm replacement of the repeater directory")
    args = parser.parse_args()
    if not args.yes:
        parser.error("back up the codeplug and pass --yes to replace the repeater directory")
    link = cps_fast.open_link(args.port)
    try:
        count = upload(link, args.file.read_bytes())
        print(f"Verified {count} repeater records")
    except (ValueError, ListError, cps_fast.FastError) as exc:
        parser.exit(1, f"{exc}\n")
    finally:
        link.close()


if __name__ == "__main__":
    main()
