/* Declaration-only subset of official pinned header, not a library or mock implementation. */
#ifndef VMAR_GEOALGSPA_H
#define VMAR_GEOALGSPA_H
#include <stdint.h>
#include <stddef.h>
typedef enum { VMAR_GEO_OK=0, VMAR_GEO_ERR_ARGUMENT=1, VMAR_GEO_ERR_NONFINITE=2, VMAR_GEO_ERR_FRAME=3, VMAR_GEO_ERR_GEOMETRY=4, VMAR_GEO_ERR_NUMALG=5, VMAR_GEO_ERR_RANGE=6, VMAR_GEO_ERR_ENV=7, VMAR_GEO_ERR_CAPACITY=8 } vmar_geo_status;
typedef struct { double data[9]; } vmar_geo_so3;
typedef struct {vmar_geo_so3 rotation;double translation[3];uint32_t to_frame,from_frame;} vmar_geo_se3;
vmar_geo_status vmar_geo_se3_identity(uint32_t frame,vmar_geo_se3 *out);
vmar_geo_status vmar_geo_se3_compose(const vmar_geo_se3 *a,const vmar_geo_se3 *b,vmar_geo_se3 *out);
vmar_geo_status vmar_geo_se3_inverse(const vmar_geo_se3 *a,vmar_geo_se3 *out);
vmar_geo_status vmar_geo_se3_apply(const vmar_geo_se3 *a,const double point[3],double out[3]);
vmar_geo_status vmar_geo_se3_exp(const double xi[6],uint32_t to_frame,uint32_t from_frame,vmar_geo_se3 *out);
vmar_geo_status vmar_geo_point_jacobian(const vmar_geo_se3 *t,const double p[3],int right,double out[18]);
#endif
