#ifndef VMAR_CIN_IK_H
#define VMAR_CIN_IK_H
#include "inverse.h"
#include "differential.h"
#ifdef __cplusplus
extern "C" {
#endif
/* mask: bits 1=x,2=y,4=z of point error in W, bit 8=all three
 * orientation components Log(R_current^T R_goal) in body frame.
 * Task rows ordered x,y,z selected then 3 orientation rows. m<=6.
 * q/lo/hi/qs/posture length qc; ts length m; cfg and packed output as inverse.h.
 * Target world pose expressed in same W as root, goal R validated if bit 8.
 * Point task uses a fixed local point; orientation log cut at pi is not smooth.
 */
vmar_cin_status vmar_cin_ik(const vmar_cin_body *b,size_t n,const double *axes,size_t ac,const vmar_geo_se3 *home,size_t hc,size_t target,unsigned mask,const double p[3],const double goal[3],const vmar_geo_so3 *goal_R,const double *q0,size_t qc,const double *lo,const double *hi,const double *ts,size_t m,const double *qs,const double *posture,const double cfg[14],double *out,size_t oc,vmar_cin_fk_detail *detail,int *numalg);
/* Flat model as B; task[15]=local point, goal point, goal R (row-major).
 * params[5*qc]=q0,lo,hi,qs,posture. cfg[14]. All lengths explicit.
 * Body/geo/NumAlg details, transport status separate from convergence. */
void vmar_cin_ik_bridge(int *n,int *frames,int *parents,int *kinds,double *axes,int *ac,double *home,int *hc,int *target,int *mask,double *task,int *taskc,double *params,int *pc,int *qc,double *ts,int *m,double *cfg,int *cc,double *out,int *oc,int *failed_body,int *geo,int *numalg,int *status);
#ifdef __cplusplus
}
#endif
#endif
