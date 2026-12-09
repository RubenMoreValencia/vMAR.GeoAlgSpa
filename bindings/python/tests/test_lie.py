import math
import unittest
from vmar_geoalgspa import GeoAlgSpa, GeometryError, LIE

class LieTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls): cls.g=GeoAlgSpa()
    def test_catalog(self):
        self.assertEqual(len(LIE),40)
        for name in LIE: self.assertEqual(len(self.g.lie_sizes(name)),3)
    def test_hat_vee(self):
        for group,x in [('so2',(.4,)),('so3',(.1,.2,.3)),('se2',(.4,2,-3)),('se3',(.1,.2,.3,4,5,6))]:
            self.assertEqual(self.g.lie(group+'_vee',self.g.lie(group+'_hat',x)),x)
    def test_se2_action(self):
        p=self.g.lie('se2_exp',(math.pi/2,0,0),(10,20))
        z=self.g.lie('se2_apply',p,(2,0))
        self.assertAlmostEqual(z[0],0,places=13);self.assertAlmostEqual(z[1],2,places=13)
    def test_se2_inverse(self):
        p=self.g.lie('se2_exp',(.2,2,3),(10,20))
        q=self.g.lie('se2_inverse',p)
        self.assertEqual(q[-2:],(20,10))
        c=self.g.lie('se2_compose',p,q)
        self.assertEqual(c[-2:],(10,10))
        self.assertAlmostEqual(c[2],0,places=13);self.assertAlmostEqual(c[3],0,places=13)
    def test_jacobians(self):
        x=(.2,0,0,1,-2,3)
        self.assertEqual(self.g.lie('se3_jr',x),self.g.lie('se3_jl',tuple(-a for a in x)))
        self.assertEqual(self.g.lie('se3_jl',(0,)*6),tuple(float(i%7==0) for i in range(36)))
    def test_rejections(self):
        p=self.g.lie('se2_identity',(10,))
        q=self.g.lie('se2_identity',(20,))
        with self.assertRaises(GeometryError) as e: self.g.lie('se2_compose',p,q)
        self.assertEqual(e.exception.status,3)
        with self.assertRaises(GeometryError) as e: self.g.lie('se2_exp',(0,1,2),(1.5,2))
        self.assertEqual(e.exception.status,3)
        with self.assertRaises(GeometryError) as e: self.g.lie('se3_jl',(7,0,0,1,2,3))
        self.assertEqual(e.exception.status,6)
        with self.assertRaises(ValueError): self.g.lie('se3_jl',(0,))
