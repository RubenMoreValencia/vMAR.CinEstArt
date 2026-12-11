#include <vmar_cinestart/cinestart.h>
#include <vmar_cinestart/prepared.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    const double I[9] = {1,0,0,0,1,0,0,0,1};
    const vmar_cin_body bodies[3] = {
        {1, SIZE_MAX, VMAR_CIN_FIXED},
        {2, 0, VMAR_CIN_REVOLUTE},
        {3, 1, VMAR_CIN_REVOLUTE}
    };
    const double axes[9] = {0,0,0, 0,0,1, 0,0,1};
    const vmar_geo_se3 home[3] = {
        {.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=1,.from_frame=1},
        {.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=1,.from_frame=2},
        {.rotation={{1,0,0,0,1,0,0,0,1}},.translation={1.5,0,0},.to_frame=2,.from_frame=3}
    };
    const double q[2] = {0,0}, v[2] = {1,2}, a[2] = {0,0};
    const vmar_cin_task_point tasks[2] = {
        {2, {1,0,0}}, {2, {0,1,0}}
    };
    vmar_cin_prepared_model *model = NULL;
    vmar_cin_prepared_detail detail;
    vmar_cin_task_state out[2];
    vmar_cin_status s = vmar_cin_prepared_create(bodies,3,axes,9,home,3,&model,&detail);
    if (s != VMAR_CIN_OK) {
        fprintf(stderr,"prepared create: %d, body %zu, geometry %d\n",s,detail.body,detail.geo);
        return 1;
    }
    printf("prepared storage: %zu bytes\n",vmar_cin_prepared_storage_bytes(model));
    s = vmar_cin_tasks2_prepared(model,q,2,v,2,a,2,tasks,2,out,2,&detail);
    vmar_cin_prepared_destroy(model);
    if (s != VMAR_CIN_OK) {
        fprintf(stderr,"prepared tasks: %d, body %zu, geometry %d, NumAlg %d\n",
                s,detail.body,detail.geo,detail.numalg);
        return 1;
    }
    if (fabs(out[0].velocity[1]-4.5)>1e-11 || fabs(out[0].acceleration[0]+10.5)>1e-11) {
        fprintf(stderr,"analytic endpoint check failed\n");
        return 1;
    }
    puts("CIN-H02 installed consumer PASS");
    return 0;
}
