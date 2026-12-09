#ifndef VMAR_CIN_SECOND_ORDER_H
#define VMAR_CIN_SECOND_ORDER_H
#include "fk.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Angular-linear body coordinates. acceleration = d(body twist)/dt,
 * bias = acceleration(q,v,0). Neither linear part is Cartesian acceleration.
 * Fixed-root scalar profile, no gravity. State rows follow input body order.
 * All arrays disjoint, aligned; capacities in elements. Numeric outputs atomic.
 * q,v,a may be NULL iff their lengths are zero; lengths equal nq=nv.
 * No heap allocation; preparation retains existing topology/FK checks. */
typedef struct { vmar_geo_se3 pose; double velocity[6], acceleration[6], bias[6]; } vmar_cin_motion2_state;
typedef struct { size_t body; int geo, numalg; } vmar_cin_second_detail;
vmar_cin_status vmar_cin_motion2(const vmar_cin_body *b,size_t n,const double *axes,size_t ac,const vmar_geo_se3 *home,size_t hc,const double *q,size_t qc,const double *v,size_t vc,const double *a,size_t alc,vmar_cin_motion2_state *out,size_t oc,vmar_cin_second_detail *detail);
/* Fixed local point. out=[Cartesian velocity W(3), acceleration W(3)].
 * Pass bias instead of acceleration to obtain the point bias. */
vmar_cin_status vmar_cin_point_acceleration(const vmar_geo_se3 *pose,const double v[6],const double a[6],const double p[3],double out[6],vmar_cin_second_detail *detail);
/* Packed body row: pose14 (R9,t3,to,from), Vb6, Ab6, cb6 (32 doubles).
 * FFI uses int lengths and indices; parent -1 is root. */
void vmar_cin_motion2_bridge(int *n,int *frames,int *parents,int *kinds,double *axes,int *ac,double *home,int *hc,double *q,int *qc,double *v,int *vc,double *a,int *alc,double *out,int *oc,int *body,int *geo,int *numalg,int *status);
void vmar_cin_point_acceleration_bridge(double *pose,double *v,double *a,double *p,double *out,int *geo,int *numalg,int *status);
#ifdef __cplusplus
}
#endif
#endif
