#ifndef VMAR_GEO_SPATIAL_H
#define VMAR_GEO_SPATIAL_H
#include "geoalgspa.h"
vmar_geo_status vmar_geo_spatial_motion(const vmar_geo_se3 *t,const double v[6],double out[6]);
#endif
