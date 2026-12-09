"""Comparative *interface* microbenchmark, not a universal speed claim."""
import json
import math
import os
import platform
import statistics
import time
from scipy.spatial.transform import Rotation
from vmar_geoalgspa import GeoAlgSpa

g=GeoAlgSpa()
w=(.2,.1,-.31)
ref=lambda: Rotation.from_rotvec(w).as_matrix()
native=lambda:g.exp_so3(w)

def measure(f):
    for _ in range(5): f()
    times=[]
    for _ in range(20):
        start=time.perf_counter_ns()
        for j in range(1000):f()
        times.append((time.perf_counter_ns()-start)/1000/1000)
    return {"median_us_per_call":statistics.median(times),
            "p95_us_per_call":sorted(times)[18],"min_us_per_call":min(times)}

result={"scope":"Python-interface SO3 exp: ctypes→C23/NumAlg versus SciPy API. Includes wrapper allocation; do not generalize.",
        "native":measure(native),"scipy":measure(ref),"repetitions":20,
        "calls_per_repetition":1000,"warmups":5,
        "platform":platform.platform(),"python":platform.python_version()}
print(json.dumps(result,indent=2))
