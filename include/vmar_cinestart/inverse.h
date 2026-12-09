#ifndef VMAR_CIN_INVERSE_H
#define VMAR_CIN_INVERSE_H
#include "core.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Residual callback e(q), effective J=-de/dq, row-major m*n. J=NULL asks
 * for residual only. Deterministic, finite values; context owned by caller.
 * No aliases. m=1..6, n=0..255. q, lower/upper, qs, posture length n,
 * ts length m. Finite bounds (use large explicit values if unconstrained).
 * cfg: [strategy 0 pinv/1 fixed/2 contextual, max_iterations 1..1000,
 * max_backtracks 1..30, expected_rank, atol, rtol, near_ratio,
 * lambda_min, lambda_max, residual_tol, step_tol, max_step,
 * beta_posture, escape_step]. All scales >0. Normalized step radius.
 * Result packed: 12 meta, q[n], residual[m], then (max_iter+1)*8 doubles.
 * Meta: termination (0 reached,1 stalled,2 iteration limit), accepted steps,
 * evaluations, initial norm, final norm, rank, class, sigma_max, retained_min,
 * final lambda, escape count, normalized path length.
 * Trace rows: accepted iteration, residual norm, normalized step norm,
 * rank at origin, classification at origin, lambda used, step kind
 * (0 initial,1 GN,2 projected gradient,3 escape), cumulative evaluations.
 * Only accepted steps recorded, unused trace rows zero. No partial outputs on
 * native errors; status=OK does NOT imply convergence. Native detail separate.
 */
#define VMAR_CIN_E_CFG 14u
#define VMAR_CIN_E_META 12u
#define VMAR_CIN_E_TRACE 8u
typedef vmar_cin_status (*vmar_cin_residual_fn)(void *ctx,const double *q,double *e,double *j);
size_t vmar_cin_inverse_size(size_t m,size_t n,size_t max_iter);
vmar_cin_status vmar_cin_inverse(size_t m,size_t n,vmar_cin_residual_fn eval,void *ctx,const double *q0,const double *lower,const double *upper,const double *ts,const double *qs,const double *posture,const double cfg[VMAR_CIN_E_CFG],double *out,size_t oc,int *numalg);
#ifdef __cplusplus
}
#endif
#endif
