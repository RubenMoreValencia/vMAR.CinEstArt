#ifndef VMAR_CIN_FK_INTERNAL_H
#define VMAR_CIN_FK_INTERNAL_H
#include <vmar_cinestart/fk.h>
vmar_cin_status vmar_cin_fk_topology(
 const vmar_cin_body *b, size_t n, const double *axes, size_t axes_count,
 const vmar_geo_se3 *home, size_t home_count,
 const double *q, size_t q_count, const size_t *order,
 const size_t *offset, const vmar_cin_dimensions *dim,
 vmar_geo_se3 *out, size_t out_count, vmar_cin_fk_detail *detail);
#endif
