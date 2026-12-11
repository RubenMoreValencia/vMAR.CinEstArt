#ifndef VMAR_CINESTART_H
#define VMAR_CINESTART_H
#include "core.h"
#include <vmar_geoalgspa/geoalgspa.h>
#ifdef __cplusplus
extern "C" {
#endif
/* T_PC(q)=T_PC(0) Exp(q S_C); axis through child reference origin.
 * geo_status receives underlying GeoAlgSpa code on geometry failure, otherwise 0
 * if a geometry operation was attempted. All pose outputs atomic. */
vmar_cin_status vmar_cin_joint_pose(vmar_cin_kind kind,const double axis[3],double q,const vmar_geo_se3 *home,vmar_geo_se3 *out,int *geo_status);
/* flat pose R9 row-major,p3, frames supplied separately; output 12 doubles. */
void vmar_cin_pose_bridge(int *kind,double *axis,double *q,double *home,int *frames,double *out,int *status,int *geo_status);
#ifdef __cplusplus
}
#endif
#include "fk.h"
#include "differential.h"
#include "diagnostic.h"
#include "inverse.h"
#include "ik.h"
#include "second_order.h"
#include "prepared.h"
#endif
