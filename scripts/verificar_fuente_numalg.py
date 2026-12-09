#!/usr/bin/env python3
"""Compare NumAlg source files with the published Git blob lock; no network needed."""
import csv
import hashlib
from pathlib import Path
import sys
root=Path(sys.argv[1]).resolve()
lock=Path(__file__).resolve().parents[1]/'docs/NUMALG_SOURCE_LOCK.csv'
failures=0
count=0
print('revision=695af3e311f42e9b931d9541d01bc447bd61f5cf')
for row in csv.DictReader(lock.open(encoding='utf-8')):
    p=root/row['path']
    if p.is_file():
        b=p.read_bytes()
        actual=hashlib.sha1(f'blob {len(b)}\0'.encode()+b).hexdigest()
    else:
        actual='MISSING'
    ok=actual==row['git_blob_sha1']
    print(f"{row['path']}\t{row['git_blob_sha1']}\t{actual}\t{'OK' if ok else 'FAIL'}")
    count+=1
    failures+=not ok
print(f"NUMALG SOURCE LOCK: {count-failures}/{count} {'PASS' if not failures else 'FAIL'}")
raise SystemExit(bool(failures))
