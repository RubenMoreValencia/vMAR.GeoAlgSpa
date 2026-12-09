from vmar_geoalgspa import GeoAlgSpa
geo=GeoAlgSpa()
print("unit3:", geo.fundamental("unit3", [3,4,12]))
print("cross:", geo.cross3([1,0,0],[0,1,0]))
print("Hamilton:", geo.hamilton([1,2,3,4],[5,6,7,8]))
r=geo.so2_from_angle(0.6)
print("SO2 compose:",geo.so2_compose(r,r))
print("SO2 apply:",geo.fundamental("so2_apply",r,[1,0]))
