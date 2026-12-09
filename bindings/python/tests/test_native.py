import math
import unittest
from vmar_geoalgspa import GeoAlgSpa, GeometryError

class NativeTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.g = GeoAlgSpa()

    def test_rotation_z_analytical(self):
        t = .8
        r=self.g.exp_so3((0,0,t))
        ideal=(math.cos(t),-math.sin(t),0,math.sin(t),math.cos(t),0,0,0,1)
        self.assertLess(max(abs(x-y) for x,y in zip(r,ideal)),1e-14)

    def test_so3_roundtrip(self):
        w=(.1,-.2,.3)
        ww=self.g.log_so3(self.g.exp_so3(w))
        self.assertLess(max(abs(x-y) for x,y in zip(w,ww)),1e-13)

    def test_quaternion_matrix_analytical(self):
        q=self.g.so3_to_quaternion(self.g.exp_so3((0,0,.4)))
        self.assertAlmostEqual(q[0],math.cos(.2),places=13)
        self.assertAlmostEqual(q[3],math.sin(.2),places=13)

    def test_quaternion_product(self):
        a=self.g.so3_to_quaternion(self.g.exp_so3((0,0,.3)))
        b=self.g.so3_to_quaternion(self.g.exp_so3((0,0,.2)))
        q=self.g.multiply_quaternions(a,b)
        self.assertAlmostEqual(q[0],math.cos(.25),places=13)

    def test_se3_roundtrip(self):
        xi=(.2,.1,-.4,1,2,3)
        pose=self.g.exp_se3(xi,10,20)
        yy=self.g.log_se3(pose,10,20)
        self.assertLess(max(abs(x-y) for x,y in zip(xi,yy)),1e-12)

    def test_frame_compose_inverse(self):
        pose=self.g.exp_se3((.2,.1,-.4,1,2,3),10,20)
        inv,fr=self.g.inverse(pose,10,20)
        self.assertEqual(fr[:2],(20,10))
        comp,fr2=self.g.compose(pose,10,20,inv,20,10)
        self.assertEqual(fr2[:2],(10,10))
        for i,v in enumerate(comp[:9]):
            self.assertAlmostEqual(v,1. if i%4==0 else 0.,places=12)

    def test_incompatible_frame_rejected(self):
        pose=self.g.exp_se3((0,0,.2,0,0,0),10,20)
        with self.assertRaises(GeometryError):
            self.g.compose(pose,10,20,pose,10,20)

    def test_adjoint_structure(self):
        pose=self.g.exp_se3((0,0,.2,1,0,0),10,20)
        adj=self.g.adjoint(pose,10,20)
        self.assertEqual(len(adj),36)
        for i in range(3):
            for j in range(3):
                self.assertAlmostEqual(adj[(i+3)*6+j+3],pose[i*3+j],places=12)

if __name__=="__main__":unittest.main()
