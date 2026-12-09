#ifndef VMAR_CIN_CORE_H
#define VMAR_CIN_CORE_H
#include <stddef.h>
#include <stdint.h>
#define VMAR_CIN_MAX_BODIES 256u
#define VMAR_CIN_ROOT SIZE_MAX
#ifdef __cplusplus
extern "C" {
#endif
typedef enum { VMAR_CIN_OK=0, VMAR_CIN_ARGUMENT=1, VMAR_CIN_NONFINITE=2, VMAR_CIN_TOPOLOGY=3, VMAR_CIN_AXIS=4, VMAR_CIN_CAPACITY=5, VMAR_CIN_NUMALG=6, VMAR_CIN_GEO=7 } vmar_cin_status;
typedef enum { VMAR_CIN_FIXED=0, VMAR_CIN_REVOLUTE=1, VMAR_CIN_PRISMATIC=2 } vmar_cin_kind;
typedef struct { uint32_t frame; size_t parent; vmar_cin_kind kind; } vmar_cin_body;
typedef struct { size_t root,nq,nv; } vmar_cin_dimensions;
/* order and offset capacities >= n; root/fixed offset SIZE_MAX; disjoint outputs. */
vmar_cin_status vmar_cin_topology(const vmar_cin_body *b,size_t n,size_t *order,size_t *offset,size_t capacity,vmar_cin_dimensions *dim);
/* Axis in child reference frame, unit to 1e-12; fixed requires zero axis/q. Output angular-linear. */
vmar_cin_status vmar_cin_joint_twist(vmar_cin_kind kind,const double axis[3],double q,double out[6]);
/* Flat interface: parent -1 root; frames positive int; offsets -1 fixed; meta=[root,nq,nv]. */
int vmar_cin_topology_flat(int n,const int *frames,const int *parents,const int *kinds,int *order,int *offset,int capacity,int meta[3]);
void vmar_cin_topology_bridge(int *n,int *frames,int *parents,int *kinds,int *order,int *offset,int *capacity,int *meta,int *status);
void vmar_cin_twist_bridge(int *kind,double *axis,double *q,double *out,int *status);
#ifdef __cplusplus
}
#endif
#endif
