from vmar_geoalgspa import GeoAlgSpa
geo=GeoAlgSpa()
xi=(0.3,1.,2.)
pose=geo.lie('se2_exp',xi,(1,2))
print('T_1_2:',pose)
print('log:',geo.lie('se2_log',pose))
print('J_l:',geo.lie('se2_jl',xi))
print('Ad:',geo.lie('se2_adjoint',pose))
