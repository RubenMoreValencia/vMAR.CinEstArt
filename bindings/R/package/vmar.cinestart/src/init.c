#include <R.h>
#include <R_ext/Rdynload.h>
#include <R_ext/Visibility.h>
#include <vmar_cinestart/cinestart.h>

static const R_CMethodDef methods[] = {
    {"vmar_cin_pose_bridge", (DL_FUNC) &vmar_cin_pose_bridge, 8},
    {"vmar_cin_topology_bridge", (DL_FUNC) &vmar_cin_topology_bridge, 9},
    {"vmar_cin_twist_bridge", (DL_FUNC) &vmar_cin_twist_bridge, 5},
    {"vmar_cin_diagnostic_bridge", (DL_FUNC) &vmar_cin_diagnostic_bridge, 18},
    {"vmar_cin_diff_bridge", (DL_FUNC) &vmar_cin_diff_bridge, 22},
    {"vmar_cin_fk_bridge", (DL_FUNC) &vmar_cin_fk_bridge, 15},
    {"vmar_cin_relative_bridge", (DL_FUNC) &vmar_cin_relative_bridge, 5},
    {"vmar_cin_point_bridge", (DL_FUNC) &vmar_cin_point_bridge, 5},
    {"vmar_cin_ik_bridge", (DL_FUNC) &vmar_cin_ik_bridge, 25},
    {"vmar_cin_motion2_bridge", (DL_FUNC) &vmar_cin_motion2_bridge, 20},
    {"vmar_cin_point_acceleration_bridge", (DL_FUNC) &vmar_cin_point_acceleration_bridge, 8},
    {NULL, NULL, 0}
};
void attribute_visible R_init_vmar_cinestart(DllInfo *dll) {
    R_registerRoutines(dll, methods, NULL, NULL, NULL);
    R_useDynamicSymbols(dll, FALSE);
    R_forceSymbols(dll, TRUE);
}
