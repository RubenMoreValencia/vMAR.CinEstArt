#ifndef VMAR_CIN_FK_H
#define VMAR_CIN_FK_H
#include "core.h"
#include <vmar_geoalgspa/geoalgspa.h>
#ifdef __cplusplus
extern "C" {
#endif
/* body is input index, SIZE_MAX for global failure; geo is underlying code or 0. */
typedef struct { size_t body; int geo; } vmar_cin_fk_detail;
/* All lengths in elements, not bytes. axes=3*n, home=n, q=nq (input order).
 * home[root] is T_Wroot: either exact identity in root frame, or external
 * world frame not among model body IDs. Root/fixed axes must be zero.
 * Output n absolute poses in input order. No partial writes; detail is separate.
 * Inputs/outputs disjoint, valid aligned buffers; q NULL allowed iff nq=0.
 * Workspace bounded by VMAR_CIN_MAX_BODIES; no dynamic allocation. */
vmar_cin_status vmar_cin_fk(const vmar_cin_body *b,size_t n,const double *axes,size_t ac,const vmar_geo_se3 *home,size_t hc,const double *q,size_t qc,vmar_geo_se3 *out,size_t oc,vmar_cin_fk_detail *detail);
/* Given T_WA and T_WB from same evaluated model/configuration, return T_AB. */
vmar_cin_status vmar_cin_relative(const vmar_geo_se3 *a,const vmar_geo_se3 *b,vmar_geo_se3 *out,int *geo);
/* Transform local point to pose destination. */
vmar_cin_status vmar_cin_point(const vmar_geo_se3 *pose,const double p[3],double out[3],int *geo);
/* Flat home/output: n rows of R9,p3,to,from (positive uint32 exactly in doubles).
 * frames/parents/kinds n int32, n<=256; lengths ac=3*n,hc=14*n,qc=nq,oc>=14*n.
 * failed_body=-1 for global failure. Outputs unchanged on error. */
int vmar_cin_fk_flat(int n,const int *frames,const int *parents,const int *kinds,const double *axes,int ac,const double *home,int hc,const double *q,int qc,double *out,int oc,int *failed_body,int *geo);
void vmar_cin_fk_bridge(int *n,int *frames,int *parents,int *kinds,double *axes,int *ac,double *home,int *hc,double *q,int *qc,double *out,int *oc,int *failed_body,int *geo,int *status);
void vmar_cin_relative_bridge(double *a,double *b,double *out,int *status,int *geo);
void vmar_cin_point_bridge(double *pose,double *p,double *out,int *status,int *geo);
#ifdef __cplusplus
}
#endif
#endif
