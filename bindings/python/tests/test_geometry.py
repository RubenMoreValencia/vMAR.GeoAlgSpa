import unittest
from vmar_geoalgspa import GeoAlgSpa, GeometryError, GEOMETRY
class Geometry(unittest.TestCase):
    def test_catalog(self):
        g=GeoAlgSpa();self.assertEqual(len(GEOMETRY),29)
        self.assertEqual(g.geometry_sizes('point_tangents6'),(18,54,21))
        self.assertEqual(g.geometry('project_line2',(1,2),(0,0,1,0)),(1.,0.,1.,2.))
    def test_degeneracy(self):
        g=GeoAlgSpa();self.assertEqual(g.geometry('segments2',(0,0,2,0),(1,0,3,0)),(5.,1.,0.,2.,0.))
        with self.assertRaises(GeometryError):g.geometry('jac_segment2',(0,0),(0,0,1,0))
    def test_ad(self):
        g=GeoAlgSpa();pose=g.lie('se3_identity',(1,));p=(1,2,3);a=pose+p+(1,)
        j=g.geometry('point_jacobian',a);self.assertEqual(j,(0,3,-2,1,0,0,-3,0,1,0,1,0,2,-1,0,0,0,1))
