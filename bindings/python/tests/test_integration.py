import unittest
from vmar_geoalgspa import GeoAlgSpa, GeometryError, INTEGRATION
class IntegrationTest(unittest.TestCase):
    def setUp(self):
        self.g=GeoAlgSpa();self.p=self.g.lie('se3_identity',[1])*3
    def test_catalog(self):
        self.assertEqual(len(INTEGRATION),7)
        self.assertEqual(self.g.integration('chain_apply',self.p,[1,2,3]),(1.,2.,3.))
        self.assertEqual(self.g.integration('chain_compose',self.p),self.p[:14])
    def test_jacobian(self):
        j=self.g.integration('chain_jacobian',self.p,[1,2,3]);self.assertEqual(len(j),54)
        for r in range(3):self.assertEqual(j[r*18:r*18+6],j[r*18+12:r*18+18])
    def test_invalid(self):
        p=list(self.p);p[27]=2
        with self.assertRaises(GeometryError) as ctx:self.g.integration('chain_compose',p)
        self.assertEqual(ctx.exception.status,3)
        with self.assertRaises(ValueError):self.g.integration('chain_compose',p[:-1])
    def test_shared_fixture(self):
        from pathlib import Path
        f=Path(__file__).resolve().parents[3]/'bindings/R/inst/extdata/e19_fixture.txt'
        for line in f.read_text().splitlines():
            id,ac,bc,oc,*rest=map(float,line.split());id,ac,bc,oc=map(int,(id,ac,bc,oc))
            op=next(k for k,v in INTEGRATION.items() if v==id)
            self.assertEqual(self.g.integration_sizes(op),(ac,bc,oc))
            got=self.g.integration(op,rest[:ac],rest[ac:ac+bc]);ref=rest[ac+bc:]
            self.assertEqual(len(got),oc)
            for a,b in zip(got,ref):self.assertLessEqual(abs(a-b),1e-12*(1+abs(b)))
