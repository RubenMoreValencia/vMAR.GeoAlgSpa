"""Verify additive GeoAlgSpa GEO-H02 symbols and FFI contracts."""
import ctypes as ct
import csv
import pathlib
import platform
import subprocess
import sys

root = pathlib.Path(__file__).resolve().parents[1]
library_path = pathlib.Path(sys.argv[1]).resolve(strict=True)
expected_symbols = set((root / "evidence/public_symbols.txt").read_text().split())
assert len(expected_symbols) == 113, f"expected candidate symbol lock 113, got {len(expected_symbols)}"
library = ct.CDLL(str(library_path))
missing = sorted(name for name in expected_symbols if not hasattr(library, name))
assert not missing, f"missing exported symbols: {missing}"
if platform.system() == "Darwin":
    command = ["nm", "-gU", str(library_path)]
else:
    command = ["nm", "-D", "--defined-only", str(library_path)]
actual = {
    line.split()[-1].lstrip("_")
    for line in subprocess.check_output(command, text=True).splitlines()
    if line.split() and line.split()[-1].lstrip("_").startswith("vmar_geo_")
}
assert actual == expected_symbols, (
    f"symbol mismatch; missing={sorted(expected_symbols-actual)}, extra={sorted(actual-expected_symbols)}"
)

sizes_t = ct.c_size_t * 3
for lock_name, protocols in (("docs/FFI_1_0_LOCK.csv", "abcde"), ("docs/FFI_F_1_0_LOCK.csv", "f")):
    rows = list(csv.DictReader((root / lock_name).open(newline="", encoding="utf-8")))
    expected_count = 123 if protocols == "abcde" else 2
    assert len(rows) == expected_count, (lock_name, len(rows))
    for row in rows:
        protocol = row["protocol"]
        op_id = int(row["id"])
        abi_fn = getattr(library, f"vmar_geo_{protocol}_abi")
        abi_fn.argtypes = []
        abi_fn.restype = ct.c_uint32 if protocol != "f" else ct.c_uint32
        assert abi_fn() == int(row["abi"]), (protocol, op_id, "ABI")
        sizes_fn = getattr(library, f"vmar_geo_{protocol}_sizes")
        sizes_fn.argtypes = [ct.c_int32, ct.POINTER(ct.c_size_t)]
        sizes_fn.restype = ct.c_int
        sizes = sizes_t()
        assert sizes_fn(op_id, sizes) == 0, (protocol, op_id, "status")
        assert list(sizes) == [int(row[k]) for k in ("a", "b", "out")], (protocol, op_id, list(sizes))
print("GEO-H02 API/ABI: 113/113 symbols PASS; A-E 123/123 and F 2/2 shapes PASS")
