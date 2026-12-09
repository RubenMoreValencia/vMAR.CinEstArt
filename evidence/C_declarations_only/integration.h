#ifndef VMAR_GEO_INTEGRATION_H
#define VMAR_GEO_INTEGRATION_H
#include "geoalgspa.h"
vmar_geo_status vmar_geo_chain_jacobian(const vmar_geo_se3 *poses,size_t n,const double p[3],double *out,size_t oc);
vmar_geo_status vmar_geo_chain_tangents(const vmar_geo_se3 *poses,size_t n,const double p[3],size_t k,const double *directions,size_t dc,double *out,size_t oc);
#endif
