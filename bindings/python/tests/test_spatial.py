import unittest
from vmar_geoalgspa import GeoAlgSpa, GeometryError
class Spatial(unittest.TestCase):
    def test_power(self):
        g=GeoAlgSpa();v=(1,2,3,4,5,6);f=(6,5,4,3,2,1)
        t=g.lie('se3_exp',(.2,.1,-.1,1,2,3),(1,2))
        self.assertAlmostEqual(g.spatial('power',g.spatial('motion',t,v),g.spatial('force',t,f))[0],56)
    def test_invalid_inertia(self):
        with self.assertRaises(GeometryError):GeoAlgSpa().spatial('inertia',(-1,)+(0,)*12)
