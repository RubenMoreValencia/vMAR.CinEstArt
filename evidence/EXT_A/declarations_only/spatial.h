#ifndef VMAR_GEO_SPATIAL_H
#define VMAR_GEO_SPATIAL_H
#include "geoalgspa.h"
vmar_geo_status vmar_geo_spatial_motion(const vmar_geo_se3 *t,const double v[6],double out[6]);
vmar_geo_status vmar_geo_spatial_force(const vmar_geo_se3 *t,const double f[6],double out[6]);
vmar_geo_status vmar_geo_spatial_cross_motion(const double v[6],const double w[6],double out[6]);
vmar_geo_status vmar_geo_spatial_cross_force(const double v[6],const double f[6],double out[6]);
vmar_geo_status vmar_geo_spatial_inertia(double mass,const double center[3],const double central[9],double out[36]);
vmar_geo_status vmar_geo_spatial_momentum(const double inertia[36],const double v[6],double out[6]);
vmar_geo_status vmar_geo_spatial_power(const double v[6],const double f[6],double *out);
#endif
