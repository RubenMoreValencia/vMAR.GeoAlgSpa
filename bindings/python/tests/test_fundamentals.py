import math
import sys
import unittest
from vmar_geoalgspa import GeoAlgSpa, GeometryError, FUNDAMENTALS

I3=(1,0,0,0,1,0,0,0,1)
I2=(1,0,0,1)
Q=(1,0,0,0)
X=(1,0,0)
Y=(0,1,0)
PI=math.pi

class FundamentalsTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.geo=GeoAlgSpa()

    def test_catalog_and_native_all_operations(self):
        # Explicit analytic fixtures for all 37 logical operations.
        cases={
            'unit2':((3,4),(),(.6,.8)), 'unit3':((3,4,12),(),(3/13,4/13,12/13)),
            'wedge2':((1,0),(0,1),(1,)), 'angle2':((1,0),(0,-1),(-PI/2,)),
            'cross3':(X,Y,(0,0,1)), 'angle3':(X,Y,(PI/2,)),
            'project2':((2,3),(1,0),(2,0)), 'project3':((2,3,4),Y,(0,3,0)),
            'skew3':(X,(),(0,0,0,0,0,-1,0,1,0)),
            'unskew3':((0,0,0,0,0,-1,0,1,0),(),X),
            'outer2':((1,2),(3,4),(3,4,6,8)),
            'outer3':(X,Y,(0,1,0,0,0,0,0,0,0)),
            'reframe2':((2,0,0,1),(0,1),(1,0,0,2)),
            'reframe3':(I3,I3,I3), 'so2_from_angle':((PI/2,),(),(0,1)),
            'so2_to_angle':((0,1),(),(PI/2,)), 'so2_compose':((0,1),(0,1),(-1,0)),
            'so2_inverse':((0,1),(),(0,-1)), 'so2_apply':((0,1),(1,0),(0,1)),
            'so2_to_matrix':((0,1),(),(0,-1,1,0)),
            'so2_from_matrix':((0,-1,1,0),(),(0,1)),
            'hamilton':((0,1,0,0),(0,0,1,0),(0,0,0,1)),
            'quat_conjugate':((1,2,3,4),(),(1,-2,-3,-4)),
            'quat_inverse':((2,0,0,0),(),(.5,0,0,0)),
            'quat_from_axis_angle':((0,0,1),(PI/2,),(math.sqrt(.5),0,0,math.sqrt(.5))),
            'quat_to_axis_angle':(Q,(),(1,0,0,0)),
            'quat_apply':(Q,Y,Y), 'so3_compose':(I3,I3,I3),
            'so3_inverse':(I3,(),I3), 'so3_apply':(I3,X,X),
            'so3_diagnostics':(I3,(),(0,1,0)), 'quat_normalize':((-2,0,0,0),(),Q),
            'quat_compose':((2,0,0,0),(-2,0,0,0),Q),
            'quat_to_so3':(Q,(),I3), 'so3_to_quat':(I3,(),Q),
            'so2_check':((0,1),(1e-12,),(1,)), 'so3_check':(I3,(1e-12,),(1,))}
        self.assertEqual(set(cases),set(FUNDAMENTALS))
        for name,(a,b,expect) in cases.items():
            with self.subTest(operation=name):
                self.assertEqual(self.geo.fundamental_sizes(name),(len(a),len(b),len(expect)))
                actual=self.geo.fundamental(name,a,b)
                self.assertTrue(all(abs(x-y)<1e-13 for x,y in zip(actual,expect)),(name,actual,expect))

    def test_shape_and_unknown_name(self):
        with self.assertRaises(ValueError):self.geo.fundamental('unit2',[1])
        with self.assertRaises(ValueError):self.geo.fundamental('unknown',[1])

    def test_invalid_geometry_status(self):
        for name,a,b in [('unit2',(0,0),()),('so2_from_matrix',(1,0,0,-1),()),('quat_inverse',(0,0,0,0),())]:
            with self.subTest(name=name),self.assertRaises(GeometryError) as result:
                self.geo.fundamental(name,a,b)
            self.assertEqual(result.exception.status,4)

    def test_nonfinite_status(self):
        with self.assertRaises(GeometryError) as result:self.geo.fundamental('unit2',[float('inf'),1])
        self.assertEqual(result.exception.status,2)

    def test_extreme_scale(self):
        mx=sys.float_info.max
        tiny=math.ulp(0.)
        for a in [(mx,mx,mx,mx),(tiny,tiny,tiny,tiny)]:
            self.assertEqual(self.geo.fundamental('quat_normalize',a),(.5,.5,.5,.5))
        self.assertEqual(self.geo.cross3((mx,mx,0),(mx,mx,0)),(0,0,0))
        with self.assertRaises(GeometryError) as result:self.geo.hamilton((mx,0,0,0),(mx,0,0,0))
        self.assertEqual(result.exception.status,6)

    def test_orientation_composition_vs_hamilton(self):
        a=(2,0,0,0);b=(-3,0,0,0)
        self.assertEqual(self.geo.hamilton(a,b),(-6,0,0,0))
        self.assertEqual(self.geo.fundamental('quat_compose',a,b),(1,0,0,0))

if __name__=='__main__':unittest.main()
