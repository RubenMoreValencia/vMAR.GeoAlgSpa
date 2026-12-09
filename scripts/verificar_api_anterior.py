"""Check actual D symbols and all 116 version/shape contracts from the D baseline."""
import ctypes as c,sys,pathlib,csv
p=pathlib.Path(sys.argv[1]);names=[s.strip().split()[-1] for s in p.read_text().splitlines() if s.strip()]
assert len(names)==98 and len(set(names))==98,names
lib=c.CDLL(sys.argv[2]);missing=[x for x in names if not hasattr(lib,x)]
assert not missing,missing
print(f'D API symbols: {len(names)}/{len(names)} PASS')
lock=pathlib.Path(__file__).resolve().parents[1]/'docs/FFI_D_LOCK.csv'
rows=list(csv.DictReader(lock.open()));assert len(rows)==116
for row in rows:
 p=row['protocol'];abi=getattr(lib,f'vmar_geo_{p}_abi');abi.argtypes=[];abi.restype=c.c_uint32
 sizes=getattr(lib,f'vmar_geo_{p}_sizes');sizes.argtypes=[c.c_int32,c.POINTER(c.c_size_t)];sizes.restype=c.c_int
 z=(c.c_size_t*3)();assert sizes(int(row['id']),z)==0
 assert [abi(),*z]==[int(row[k]) for k in ('abi','a','b','out')],row
print(f'D FFI ABI and shapes: {len(rows)}/{len(rows)} PASS')
