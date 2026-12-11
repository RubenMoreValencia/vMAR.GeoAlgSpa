import math
import unittest
from vmar_geoalgspa import GeoAlgSpa, GeometryError, TASK

class TaskGeometryTest(unittest.TestCase):
    def setUp(self): self.g=GeoAlgSpa()
    def pose(self, xi, frame=7): return self.g.lie('se3_exp',xi,[frame,frame])
    def test_pose_error_identity_and_catalog(self):
        xi=(.2,-.1,.05,.3,-.4,.2); ref=self.pose((0,0,0,0,0,0)); actual=self.pose(xi)
        self.assertEqual(len(TASK),2)
        got=self.g.se3_pose_error(ref,actual)
        for a,b in zip(got,xi): self.assertAlmostEqual(a,b,places=12)
    def test_log_differential_inverse(self):
        xi=(.2,-.1,.05,.3,-.4,.2)
        for right in (False,True):
            j=self.g.lie('se3_jr' if right else 'se3_jl',xi)
            d=self.g.se3_log_differential(xi,right)
            for i in range(6):
                for k in range(6):
                    s=sum(j[6*i+l]*d[6*l+k] for l in range(6))
                    self.assertAlmostEqual(s,1.0 if i==k else 0.0,places=11)
    def test_chart_boundaries(self):
        self.g.se3_log_differential((1e-10,0,0,1,2,3),True)
        self.g.se3_log_differential((math.pi-1e-7,0,0,0,0,0),True)
        with self.assertRaises(GeometryError) as ctx: self.g.se3_log_differential((math.pi,0,0,0,0,0),True)
        self.assertEqual(ctx.exception.status,4)
        with self.assertRaises(GeometryError) as ctx: self.g.se3_log_differential((math.pi+1e-6,0,0,0,0,0),True)
        self.assertEqual(ctx.exception.status,6)
    def test_frame_mismatch(self):
        ref=self.pose((0,0,0,0,0,0),7);actual=self.pose((0,0,0,0,0,0),8)
        with self.assertRaises(GeometryError) as ctx: self.g.se3_pose_error(ref,actual)
        self.assertEqual(ctx.exception.status,3)
