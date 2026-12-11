#ifndef VMAR_CIN_PREPARED_H
#define VMAR_CIN_PREPARED_H
#include "second_order.h"
#ifdef __cplusplus
extern "C" {
#endif

#define VMAR_CIN_MAX_TASKS 256u
#define VMAR_CIN_PREPARED_ABI 12000

/* Immutable, caller-independent model. Creation owns one bounded allocation;
 * evaluation performs no allocation and may be called concurrently. */
typedef struct vmar_cin_prepared_model vmar_cin_prepared_model;
typedef struct { size_t body; double point[3]; } vmar_cin_task_point;
typedef struct {
 double position[3], velocity[3], acceleration[3], bias[3];
} vmar_cin_task_state;
typedef struct { size_t body; int geo, numalg; } vmar_cin_prepared_detail;

int vmar_cin_prepared_abi(void);
vmar_cin_status vmar_cin_prepared_query(const vmar_cin_prepared_model *model,
 size_t *body_count, vmar_cin_dimensions *dimensions);
size_t vmar_cin_prepared_storage_bytes(const vmar_cin_prepared_model *model);
vmar_cin_status vmar_cin_prepared_create(
 const vmar_cin_body *bodies, size_t n, const double *axes, size_t axes_count,
 const vmar_geo_se3 *home, size_t home_count,
 vmar_cin_prepared_model **out, vmar_cin_prepared_detail *detail);
void vmar_cin_prepared_destroy(vmar_cin_prepared_model *model);
vmar_cin_status vmar_cin_motion2_prepared(
 const vmar_cin_prepared_model *model,
 const double *q, size_t q_count, const double *v, size_t v_count,
 const double *a, size_t a_count,
 vmar_cin_motion2_state *out, size_t out_count,
 vmar_cin_prepared_detail *detail);
vmar_cin_status vmar_cin_tasks2_prepared(
 const vmar_cin_prepared_model *model,
 const double *q, size_t q_count, const double *v, size_t v_count,
 const double *a, size_t a_count,
 const vmar_cin_task_point *tasks, size_t task_count,
 vmar_cin_task_state *out, size_t out_count,
 vmar_cin_prepared_detail *detail);

/* The prepared model handle is process-local and opaque; never serialize it. */

#ifdef __cplusplus
}
#endif
#endif
