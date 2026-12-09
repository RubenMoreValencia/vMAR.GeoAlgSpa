"""Freeze the 107 public symbols and all 123 FFI contracts of accepted E."""
import ctypes as c, csv, pathlib, sys, subprocess, platform
root=pathlib.Path(__file__).resolve().parents[1]
expected=set((root/'historical/MP-F3-E_evidence/public_symbols.txt').read_text().split())
assert len(expected)==107
lib=c.CDLL(sys.argv[1]);missing=[x for x in expected if not hasattr(lib,x)];assert not missing,missing
if platform.system()=='Darwin': cmd=['nm','-gU',sys.argv[1]]
else: cmd=['nm','-D','--defined-only',sys.argv[1]]
actual={line.split()[-1].lstrip('_') for line in subprocess.check_output(cmd,text=True).splitlines() if line.split() and line.split()[-1].lstrip('_').startswith('vmar_geo_')}
assert actual==expected,(sorted(expected-actual),sorted(actual-expected))
print('E public symbols: 107/107 PASS; no additional vmar_geo_ symbols')
rows=list(csv.DictReader((root/'docs/FFI_1_0_LOCK.csv').open()));assert len(rows)==123
for row in rows:
 p=row['protocol'];abi=getattr(lib,f'vmar_geo_{p}_abi');abi.argtypes=[];abi.restype=c.c_uint32
 sizes=getattr(lib,f'vmar_geo_{p}_sizes');sizes.argtypes=[c.c_int32,c.POINTER(c.c_size_t)];sizes.restype=c.c_int
 z=(c.c_size_t*3)();assert sizes(int(row['id']),z)==0
 assert [abi(),*z]==[int(row[k]) for k in ('abi','a','b','out')],row
print('E FFI ABI and shapes: 123/123 PASS')
