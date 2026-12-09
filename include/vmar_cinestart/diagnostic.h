#ifndef VMAR_CIN_DIAGNOSTIC_H
#define VMAR_CIN_DIAGNOSTIC_H
#include "core.h"
#ifdef __cplusplus
extern "C" {
#endif
#define VMAR_CIN_TASK_MAX 6u
#define VMAR_CIN_D_META 15u
/* m=1..6, n=0..255; k=min(m,n). Required packed doubles:
 * 15 + k + m*k + k*n + 2*n*m + m*m + n + m.
 * row-major arrays: meta, sigma, U, Vt, A+, damped A+, Ptask,
 * Pnull*z, Ptask*y. Meta: rank, expected, task_deficit, nullity,
 * classification (0 regular,1 near,2 deficit,3 exceeds expected),
 * threshold, sigma_max, retained_min, retained_condition, task_condition,
 * log_task_volume, expected_ratio, reconstruction, orth_left, orth_right.
 * +Inf condition / -Inf log volume are intentional unavailable/zero-volume
 * conventions. Expected rank is caller hypothesis, not inferred structure.
 * A=diag(task_scale) J diag(joint_scale); outputs in scaled coordinates.
 * z and y are dimensionless trial vectors. lambda>0; near in (0,1].
 * No alias between buffers; capacities in doubles; output atomic, separate
 * NumAlg detail; heap workspace allocated/released per call, no global state.
 * n=0 permits NULL J/joint_scale/z, no NumAlg SVD for empty domain. */
size_t vmar_cin_diagnostic_size(size_t m,size_t n);
vmar_cin_status vmar_cin_diagnostic(size_t m,size_t n,const double *j,size_t jc,const double *ts,size_t tc,const double *qs,size_t sc,size_t expected,double atol,double rtol,double near,double lambda,const double *z,size_t zc,const double *y,size_t yc,double *out,size_t oc,int *numalg);
/* Flat bridge uses explicit lengths, expected rank and 4 config values
 * [atol,rtol,near,lambda]; output same packed layout. */
void vmar_cin_diagnostic_bridge(int *m,int *n,double *j,int *jc,double *ts,int *tc,double *qs,int *sc,int *expected,double *cfg,double *z,int *zc,double *y,int *yc,double *out,int *oc,int *status,int *numalg);
#ifdef __cplusplus
}
#endif
#endif
