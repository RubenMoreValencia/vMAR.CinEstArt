#ifndef VMAR_CIN_PREPARED_INTERNAL_H
#define VMAR_CIN_PREPARED_INTERNAL_H
#include <vmar_cinestart/prepared.h>
#include <stdint.h>
#define VMAR_CIN_PREPARED_MAGIC UINT64_C(0x43494e5052455031)
struct vmar_cin_prepared_model {
 uint64_t magic;
 size_t n;
 vmar_cin_dimensions dim;
 vmar_cin_body bodies[VMAR_CIN_MAX_BODIES];
 size_t order[VMAR_CIN_MAX_BODIES], offset[VMAR_CIN_MAX_BODIES];
 double axes[3*VMAR_CIN_MAX_BODIES];
 vmar_geo_se3 home[VMAR_CIN_MAX_BODIES];
};
static inline int vmar_cin_prepared_valid(const vmar_cin_prepared_model *m) {
 return m && m->magic==VMAR_CIN_PREPARED_MAGIC && m->n>0 &&
        m->n<=VMAR_CIN_MAX_BODIES && m->dim.root<m->n &&
        m->dim.nq==m->dim.nv && m->dim.nq<VMAR_CIN_MAX_BODIES;
}
#endif
