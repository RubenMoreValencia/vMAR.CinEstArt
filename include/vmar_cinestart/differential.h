#ifndef VMAR_CIN_DIFFERENTIAL_H
#define VMAR_CIN_DIFFERENTIAL_H
#include "fk.h"
#ifdef __cplusplus
extern "C" {
#endif
#define VMAR_CIN_MAX_DIRECTIONS 32u
/* Same model/length/frame contracts as FK. Fixed base, scalar joints, nq=nv.
 * target is input body index. p is a fixed point in target frame.
 * Result is 15 x nq row-major: rows 0:3 point velocity in W, 3:9 body
 * twist (T^-1 dT), 9:15 spatial twist (dT T^-1), angular first.
 * Columns follow input order of nonfixed joints; other branches exact zero.
 * q may be NULL iff qc=0; output may be NULL iff logical length=0.
 * All buffers disjoint, valid, aligned; capacity in doubles. Atomic numerical
 * output, detail separate; no allocation. Root/fixed-only models supported. */
vmar_cin_status vmar_cin_jacobians(const vmar_cin_body *b,size_t n,const double *axes,size_t ac,const vmar_geo_se3 *home,size_t hc,const double *q,size_t qc,size_t target,const double p[3],double *out,size_t oc,vmar_cin_fk_detail *detail);
/* Directions D (nq x nd row-major, nd=1..32); output 15 x nd = J D.
 * For nq=0, D may be NULL and output is zero. Fixed local point, no dp term. */
vmar_cin_status vmar_cin_tangents(const vmar_cin_body *b,size_t n,const double *axes,size_t ac,const vmar_geo_se3 *home,size_t hc,const double *q,size_t qc,size_t target,const double p[3],const double *directions,size_t dc,size_t nd,double *out,size_t oc,vmar_cin_fk_detail *detail);
/* Recursive all-body velocity: output n x 12, each row [body(6),spatial(6)].
 * v length nv; no base motion. qdot=v only for this scalar-joint profile. */
vmar_cin_status vmar_cin_velocities(const vmar_cin_body *b,size_t n,const double *axes,size_t ac,const vmar_geo_se3 *home,size_t hc,const double *q,size_t qc,const double *v,size_t vc,double *out,size_t oc,vmar_cin_fk_detail *detail);
/* Flat model format as B. op=1 Jacobians (pc=3, dc=nd=0), op=2 tangents
 * (pc=3, dc=qc*nd), op=3 velocities (target=-1,pc=0,dc=qc,nd=1).
 * R bridge pointers valid and lengths explicit. No partial numerical writes. */
int vmar_cin_diff_flat(int op,int n,const int *frames,const int *parents,const int *kinds,const double *axes,int ac,const double *home,int hc,const double *q,int qc,int target,const double *p,int pc,const double *dirs,int dc,int nd,double *out,int oc,int *failed_body,int *geo);
void vmar_cin_diff_bridge(int *op,int *n,int *frames,int *parents,int *kinds,double *axes,int *ac,double *home,int *hc,double *q,int *qc,int *target,double *p,int *pc,double *dirs,int *dc,int *nd,double *out,int *oc,int *failed_body,int *geo,int *status);
#ifdef __cplusplus
}
#endif
#endif
