#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
# Copyright (c) 2026 The RadioFoundry Authors
"""tools/repeaters/rptlist.py, the repeater list builder (docs/spec/repeater-list.md), with made-up repeaters"""
import csv
import io
import os
import random
import sys
import subprocess
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools/repeaters"))
import rptlist  # noqa: E402

SIM_CSV = Path(__file__).resolve().parent / "sim/sim_repeaters.csv"

def rows_of(text):
    return list(csv.DictReader(ln for ln in io.StringIO(text) if not ln.startswith("#")))


def write_csv(rows):
    s = io.StringIO()
    rptlist.write_rows(rows, s)
    return s.getvalue()


def build(rows, **kw):
    report = {}
    with tempfile.NamedTemporaryFile("w", suffix=".csv", delete=False, encoding="utf-8") as f:
        f.write(write_csv(rows))
    try:
        recs = rptlist.merge([rptlist.read_csv(f.name, report)], report)
    finally:
        os.unlink(f.name)
    return rptlist.ListFile(rptlist.encode(recs, built=0, **kw)), report


def rand_rows(n, seed=1):
    rnd = random.Random(seed)
    out = []
    for i in range(n):
        lat = rnd.uniform(-89.5, 89.5)
        lon = rnd.uniform(-180, 180)
        if i % 10 == 0:
            lon = rnd.choice([-179.9, 179.9]) + rnd.uniform(-0.1, 0.1)   # near the date line
        f = rnd.choice([145.0, 146.0, 440.0]) + rnd.randrange(400) * 0.0025
        lon = max(-180, min(180, lon))
        out.append({"call": f"T{i:05d}", "name": f"Town {i % 37}", "lat": f"{lat:.5f}", "lon": f"{lon:.5f}", "exact": "1",
                    "freq_mhz": rptlist.mhz(f), "input_mhz": rptlist.mhz(f + 0.6), "modes": rnd.choice(["fm", "dstar", "dmr", "fm+ysf", "p25"])})
    return out


class Fields(unittest.TestCase):
    def test_call_order_is_text_order(self):
        calls = ["", "A", "AA", "Q1ABC", "Q1ABC  B", "Q1ABD", "N0CALL", "Q1AW", "Q1AW-L", "Q1AW/R", "ZZ9ZZZ"]
        for c in calls:
            self.assertEqual(rptlist.call_unpack(rptlist.call_pack(c)), c)
        self.assertEqual(sorted(calls, key=rptlist.call_pack), sorted(calls, key=lambda c: c.ljust(8)))

    def test_dstar_module_moves_to_eighth(self):
        self.assertEqual(rptlist.call_clean("q1abc b"), "Q1ABC  B")
        self.assertEqual(rptlist.call_clean("QJ4ABC  C"), "QJ4ABC C")

    def test_tone_tables(self):
        self.assertEqual(len(rptlist.CTCSS), 51)
        self.assertEqual(len(rptlist.DCS), 104)
        self.assertEqual(rptlist.tone_index("tone", "100.0"), (13, 1 << rptlist.TONE_SHIFT))
        self.assertEqual(rptlist.tone_index("dcs", "D023I"), (1, (3 << rptlist.TONE_SHIFT) | rptlist.F_DCS_INV))
        self.assertEqual(rptlist.tone_index("tone", "101.1"), (0, 0))

    def test_position_resolution(self):
        for lat, lon in ((45.123456, -122.654321), (-89.99, 179.99), (0.00001, -0.00001)):
            self.assertLess(abs(rptlist.lat_pack(lat) / rptlist.LAT_SCALE - lat), 1.1e-5)
            self.assertLess(abs(rptlist.lon_pack(lon) / rptlist.LON_SCALE - lon), 2.2e-5)


class FileFormat(unittest.TestCase):
    def test_round_trip(self):
        rows = [{"call": "N0CALL B", "name": "Hilltop, VT", "lat": "44.5", "lon": "-72.6", "exact": "1",
                 "freq_mhz": "145.33", "input_mhz": "144.73", "modes": "dstar"},
                {"call": "Q0FM", "name": "Valley", "lat": "-33.9", "lon": "151.2", "exact": "0", "freq_mhz": "146.94",
                 "input_mhz": "146.34", "modes": "fm+dmr", "tone_mode": "tsql", "tone": "100", "dmr_cc": "0",
                 "on_air": "0"},
                {"call": "K0P25", "name": "Valley", "lat": "40", "lon": "-105", "freq_mhz": "449.0",
                 "input_mhz": "1290.0", "modes": "p25", "p25_nac": "293"}]
        lf, report = build(rows, source="test")
        self.assertEqual(lf.count, 3)
        self.assertEqual(lf.name_count, 2)           # "Valley" stored once
        self.assertEqual(lf.source, "test")
        by = {lf.rec(i)["call"]: lf.rec(i) for i in range(lf.count)}
        a = by["N0CALL B"]
        self.assertEqual((a["freq_hz"], a["input_hz"], a["modes"], a["exact"]), (145330000, 144730000, ["dstar"], True))
        b = by["Q0FM"]
        self.assertEqual((b["tone_mode"], b["tone"], b["cc"], b["on_air"], b["modes"]), ("tsql", 100.0, 0, False,
                                                                                       ["fm", "dmr"]))
        c = by["K0P25"]
        self.assertEqual((c["input_hz"], c["nac"], c["cc"]), (None, 0x293, None))
        self.assertEqual(report.get("input not stored (too far)"), 1)

    def test_size(self):
        lf, _ = build(rand_rows(1000))
        # 24 octets a repeater, 2 for the call sign index, the band table and the names
        self.assertLess(lf.size, 1000 * 26 + 400 + 37 * 12 + 64 + 16)

    def test_damage_found(self):
        lf, _ = build(rand_rows(10))
        data = bytearray(lf.data)
        data[200] ^= 1
        with self.assertRaises(rptlist.ListError):
            rptlist.ListFile(bytes(data))

    def test_near_matches_brute_force(self):
        rows = rand_rows(3000)
        lf, _ = build(rows)
        all_recs = [lf.rec(i) for i in range(lf.count)]
        rnd = random.Random(7)
        points = [(rnd.uniform(-85, 85), rnd.uniform(-180, 180)) for _ in range(40)] + [(10, 179.95), (-20, -179.9),
                                                                                         (88, 0), (-88, 90)]
        for lat, lon in points:
            for km in (50, 400, 1500):
                got = sorted(r["call"] for _, _, r in lf.near(lat, lon, km))
                want = sorted(r["call"] for r in all_recs if rptlist.distance(lat, lon, r["lat"], r["lon"])[0] <= km)
                self.assertEqual(got, want, (lat, lon, km))

    def test_near_mode_filter_and_order(self):
        lf, _ = build(rand_rows(2000))
        got = lf.near(40, -100, 2000, rptlist.MODE_BIT["dmr"])
        self.assertTrue(got)
        self.assertTrue(all("dmr" in r["modes"] for _, _, r in got))
        self.assertEqual([d for d, _, _ in got], sorted(d for d, _, _ in got))

    def test_find(self):
        lf, _ = build(rand_rows(500))
        self.assertEqual([r["call"] for r in lf.find("T0001")], [f"T0001{i}" for i in range(10)])
        self.assertEqual([r["call"] for r in lf.find("t00123")], ["T00123"])
        self.assertEqual(lf.find("X"), [])

    def test_merge_joins_modes(self):
        rows = [{"call": "Q1X", "lat": "40", "lon": "-100", "freq_mhz": "445.5", "modes": "fm"},
                {"call": "Q1X", "lat": "40.1", "lon": "-100.1", "exact": "1", "freq_mhz": "445.5", "modes": "ysf"}]
        lf, report = build(rows)
        self.assertEqual(lf.count, 1)
        r = lf.rec(0)
        self.assertEqual((r["modes"], r["exact"], round(r["lat"], 3)), (["fm", "ysf"], True, 40.1))
        self.assertEqual(report["duplicate merged"], 1)

    def test_deterministic(self):
        rows = rand_rows(200)
        self.assertEqual(build(rows)[0].data, build(list(reversed(rows)))[0].data)


class EndToEnd(unittest.TestCase):
    def test_build_command(self):
        with tempfile.TemporaryDirectory() as d:
            out = os.path.join(d, "list.bin")
            self.assertEqual(rptlist.main(["build", str(SIM_CSV), "--out", out, "--near", "42.36,-71.06", "--km", "15",
                                           "--modes", "dstar", "--built", "0"]), 0)
            with open(out, "rb") as f:
                lf = rptlist.ListFile(f.read())
            calls = [lf.rec(i)["call"] for i in range(lf.count)]
            self.assertTrue(calls)
            self.assertTrue(all(c.startswith("Q") for c in calls))

    def test_service_filter_c_reader(self):
        rows = rows_of(SIM_CSV.read_text())
        lf, _ = build(rows)
        with tempfile.TemporaryDirectory() as d:
            f = Path(d) / "list.bin"
            f.write_bytes(lf.data)
            reader = Path(__file__).resolve().with_name("rptListTest")
            def calls(*args):
                lines = subprocess.check_output([str(reader), str(f), *args], text=True).splitlines()
                return {lf.rec(int(line.split()[0]))["call"] for line in lines[1:]}
            for args in [("near", "42.35", "-71.08", "150", "0"), ("find", "Q", "0")]:
                ham = calls(*args, "1")
                gmrs = calls(*args, "2")
                self.assertEqual(gmrs, {"QGMRS1"})
                self.assertTrue(ham)
                self.assertFalse(ham & gmrs)
                self.assertEqual(calls(*args, "0"), ham | gmrs)

    def test_simulator_list_is_current(self):
        """tests/host/sim/sim_repeaters.c is rptlist.py's carray of sim_repeaters.csv (the Build line in it)"""
        with tempfile.TemporaryDirectory() as d:
            out = os.path.join(d, "sample.rlst")
            with open(os.devnull, "w") as null:
                old, sys.stdout = sys.stdout, null
                try:
                    rptlist.main(["build", str(SIM_CSV), "--source", "sample", "--built", "1796083200", "--out", out])
                finally:
                    sys.stdout = old
            buf = io.StringIO()
            old, sys.stdout = sys.stdout, buf
            try:
                rptlist.main(["carray", out, "--name", "sim_repeaters"])
            finally:
                sys.stdout = old
        self.assertEqual(buf.getvalue(), (SIM_CSV.parent / "sim_repeaters.c").read_text(encoding="utf-8"))


class Upload(unittest.TestCase):
    def test_safe_map_and_verified_upload(self):
        import upload
        class Mock:
            def __init__(self, base, end, features="REPEATER_LIST"):
                self.base, self.end, self.features = base, end, features
                self.writes = []
                self.blocks = {}
            def request(self, *args, **kwargs):
                return 0, f"features={self.features}\n".encode()
            def info(self):
                return {"base": self.base, "end": self.end, "writable": True}
            def begin(self, mode): pass
            def commit(self): pass
            def abort(self): pass
            def write_block(self, addr, data):
                self.writes.append(addr)
                self.blocks[addr] = data
            def read_block(self, addr): return self.blocks[addr]
        data, _ = build(rows_of(SIM_CSV.read_text()))
        for base, end in ((0, 0x1120000), (0x700000, 0x800000)):
            m = Mock(base, end)
            self.assertEqual(upload.upload(m, data.data), data.count)
            self.assertEqual(m.writes[0], end - upload.SIZE)
            self.assertEqual(m.writes[-1], m.writes[0])
            self.assertTrue(all(end - upload.SIZE <= a < end for a in m.writes))
        for m in (Mock(0, 0x80000), Mock(0, 0x1120000, "")):
            with self.assertRaises(ValueError):
                upload.upload(m, data.data)
            self.assertEqual(m.writes, [])


if __name__ == "__main__":
    unittest.main()
