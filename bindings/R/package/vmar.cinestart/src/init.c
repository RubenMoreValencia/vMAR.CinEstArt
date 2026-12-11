#include <R.h>
#include <Rinternals.h>
#include <R_ext/Rdynload.h>
#include <R_ext/Visibility.h>
#include <vmar_cinestart/cinestart.h>
#include <vmar_cinestart/prepared.h>
#include <string.h>
#include <math.h>

static void cin_prepared_finalizer(SEXP ptr) {
    vmar_cin_prepared_model *m=(vmar_cin_prepared_model*)R_ExternalPtrAddr(ptr);
    if(m){vmar_cin_prepared_destroy(m);R_ClearExternalPtr(ptr);}
}
static vmar_cin_prepared_model *cin_prepared_get(SEXP ptr) {
    if(TYPEOF(ptr)!=EXTPTRSXP)return NULL;
    return (vmar_cin_prepared_model*)R_ExternalPtrAddr(ptr);
}
static SEXP cin_matrix(const double *x,size_t rows,size_t cols) {
    SEXP ans=PROTECT(allocMatrix(REALSXP,(int)rows,(int)cols));
    for(size_t i=0;i<rows;i++)for(size_t j=0;j<cols;j++)REAL(ans)[i+rows*j]=x[i*cols+j];
    UNPROTECT(1);return ans;
}
static SEXP cin_prepared_result(const double *position,const double *velocity,
 const double *acceleration,const double *bias,size_t n) {
    SEXP ans=PROTECT(allocVector(VECSXP,4));
    SET_VECTOR_ELT(ans,0,cin_matrix(position,n,3));
    SET_VECTOR_ELT(ans,1,cin_matrix(velocity,n,3));
    SET_VECTOR_ELT(ans,2,cin_matrix(acceleration,n,3));
    SET_VECTOR_ELT(ans,3,cin_matrix(bias,n,3));
    SEXP names=PROTECT(allocVector(STRSXP,4));
    SET_STRING_ELT(names,0,mkChar("position"));SET_STRING_ELT(names,1,mkChar("velocity"));
    SET_STRING_ELT(names,2,mkChar("acceleration"));SET_STRING_ELT(names,3,mkChar("bias"));
    setAttrib(ans,R_NamesSymbol,names);UNPROTECT(2);return ans;
}
static SEXP cin_prepared_create_call(SEXP frames,SEXP parents,SEXP kinds,SEXP axes,SEXP home) {
    if(TYPEOF(frames)!=INTSXP||TYPEOF(parents)!=INTSXP||TYPEOF(kinds)!=INTSXP||
       TYPEOF(axes)!=REALSXP||TYPEOF(home)!=REALSXP)error("CinEstArt: invalid prepared-model inputs");
    R_xlen_t n=XLENGTH(frames);
    if(n<1||n>256||XLENGTH(parents)!=n||XLENGTH(kinds)!=n||XLENGTH(axes)!=3*n||XLENGTH(home)!=14*n)
        error("CinEstArt: prepared-model dimensions");
    vmar_cin_body b[VMAR_CIN_MAX_BODIES];vmar_geo_se3 h[VMAR_CIN_MAX_BODIES];
    for(R_xlen_t i=0;i<n;i++){
        int f=INTEGER(frames)[i],p=INTEGER(parents)[i],k=INTEGER(kinds)[i];
        if(f<=0||p< -1||k<0||k>2)error("CinEstArt: invalid body row %d",(int)i);
        b[i]=(vmar_cin_body){(uint32_t)f,p<0?SIZE_MAX:(size_t)p,(vmar_cin_kind)k};
        const double *x=REAL(home)+14*i;
        for(int j=12;j<14;j++)if(!R_FINITE(x[j])||x[j]<1.||x[j]>4294967295.||floor(x[j])!=x[j])error("CinEstArt: invalid home frame row %d",(int)i);
        memcpy(h[i].rotation.data,x,9*sizeof(double));memcpy(h[i].translation,x+9,3*sizeof(double));
        h[i].to_frame=(uint32_t)x[12];h[i].from_frame=(uint32_t)x[13];
    }
    vmar_cin_prepared_model *m=NULL;vmar_cin_prepared_detail d;
    int s=vmar_cin_prepared_create(b,(size_t)n,REAL(axes),(size_t)(3*n),h,(size_t)n,&m,&d);
    if(s)error("CinEstArt %d; body %d; GeoAlgSpa %d",s,d.body==SIZE_MAX?-1:(int)d.body,d.geo);
    SEXP ptr=PROTECT(R_MakeExternalPtr(m,R_NilValue,R_NilValue));
    SEXP klass=PROTECT(mkString("vmar_cin_prepared_model"));
    classgets(ptr,klass);R_RegisterCFinalizerEx(ptr,cin_prepared_finalizer,TRUE);UNPROTECT(2);return ptr;
}
static SEXP cin_motion2_prepared_call(SEXP ptr,SEXP q,SEXP v,SEXP a) {
    vmar_cin_prepared_model *m=cin_prepared_get(ptr);size_t n;vmar_cin_dimensions dim;
    if(!m||TYPEOF(q)!=REALSXP||TYPEOF(v)!=REALSXP||TYPEOF(a)!=REALSXP||vmar_cin_prepared_query(m,&n,&dim))error("CinEstArt: invalid prepared model or vectors");
    if(XLENGTH(q)!=(R_xlen_t)dim.nq||XLENGTH(v)!=(R_xlen_t)dim.nq||XLENGTH(a)!=(R_xlen_t)dim.nq)error("CinEstArt: q, v and a dimensions");
    vmar_cin_motion2_state out[VMAR_CIN_MAX_BODIES];vmar_cin_prepared_detail d;
    int s=vmar_cin_motion2_prepared(m,REAL(q),dim.nq,REAL(v),dim.nq,REAL(a),dim.nq,out,n,&d);
    if(s)error("CinEstArt %d; body %d; GeoAlgSpa %d; NumAlg %d",s,d.body==SIZE_MAX?-1:(int)d.body,d.geo,d.numalg);
    double pose[14*VMAR_CIN_MAX_BODIES],vel[6*VMAR_CIN_MAX_BODIES],acc[6*VMAR_CIN_MAX_BODIES],bias[6*VMAR_CIN_MAX_BODIES];
    for(size_t i=0;i<n;i++){memcpy(pose+14*i,out[i].pose.rotation.data,9*sizeof(double));memcpy(pose+14*i+9,out[i].pose.translation,3*sizeof(double));pose[14*i+12]=out[i].pose.to_frame;pose[14*i+13]=out[i].pose.from_frame;memcpy(vel+6*i,out[i].velocity,6*sizeof(double));memcpy(acc+6*i,out[i].acceleration,6*sizeof(double));memcpy(bias+6*i,out[i].bias,6*sizeof(double));}
    SEXP ans=PROTECT(allocVector(VECSXP,4));SET_VECTOR_ELT(ans,0,cin_matrix(pose,n,14));SET_VECTOR_ELT(ans,1,cin_matrix(vel,n,6));SET_VECTOR_ELT(ans,2,cin_matrix(acc,n,6));SET_VECTOR_ELT(ans,3,cin_matrix(bias,n,6));
    SEXP names=PROTECT(allocVector(STRSXP,4));SET_STRING_ELT(names,0,mkChar("pose"));SET_STRING_ELT(names,1,mkChar("velocity"));SET_STRING_ELT(names,2,mkChar("acceleration"));SET_STRING_ELT(names,3,mkChar("bias"));setAttrib(ans,R_NamesSymbol,names);UNPROTECT(2);return ans;
}
static SEXP cin_tasks2_prepared_call(SEXP ptr,SEXP q,SEXP v,SEXP a,SEXP bodies,SEXP points) {
    vmar_cin_prepared_model *m=cin_prepared_get(ptr);size_t n;vmar_cin_dimensions dim;
    if(!m||TYPEOF(q)!=REALSXP||TYPEOF(v)!=REALSXP||TYPEOF(a)!=REALSXP||TYPEOF(bodies)!=INTSXP||TYPEOF(points)!=REALSXP||vmar_cin_prepared_query(m,&n,&dim))error("CinEstArt: invalid prepared-task inputs");
    R_xlen_t nt=XLENGTH(bodies);
    if(nt>VMAR_CIN_MAX_TASKS||XLENGTH(points)!=3*nt||XLENGTH(q)!=(R_xlen_t)dim.nq||XLENGTH(v)!=(R_xlen_t)dim.nq||XLENGTH(a)!=(R_xlen_t)dim.nq)error("CinEstArt: task dimensions");
    vmar_cin_task_point task[VMAR_CIN_MAX_TASKS];vmar_cin_task_state out[VMAR_CIN_MAX_TASKS];
    for(R_xlen_t i=0;i<nt;i++){int bi=INTEGER(bodies)[i];if(bi<0||(size_t)bi>=n)error("CinEstArt: invalid task body %d",(int)i);task[i].body=(size_t)bi;memcpy(task[i].point,REAL(points)+3*i,3*sizeof(double));}
    vmar_cin_prepared_detail d;int s=vmar_cin_tasks2_prepared(m,REAL(q),dim.nq,REAL(v),dim.nq,REAL(a),dim.nq,task,(size_t)nt,out,(size_t)nt,&d);
    if(s)error("CinEstArt %d; body %d; GeoAlgSpa %d; NumAlg %d",s,d.body==SIZE_MAX?-1:(int)d.body,d.geo,d.numalg);
    double pos[3*VMAR_CIN_MAX_TASKS],vel[3*VMAR_CIN_MAX_TASKS],acc[3*VMAR_CIN_MAX_TASKS],bias[3*VMAR_CIN_MAX_TASKS];
    for(size_t i=0;i<(size_t)nt;i++){memcpy(pos+3*i,out[i].position,3*sizeof(double));memcpy(vel+3*i,out[i].velocity,3*sizeof(double));memcpy(acc+3*i,out[i].acceleration,3*sizeof(double));memcpy(bias+3*i,out[i].bias,3*sizeof(double));}
    return cin_prepared_result(pos,vel,acc,bias,(size_t)nt);
}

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
static const R_CallMethodDef call_methods[] = {
    {"cin_prepared_create_call", (DL_FUNC) &cin_prepared_create_call, 5},
    {"cin_motion2_prepared_call", (DL_FUNC) &cin_motion2_prepared_call, 4},
    {"cin_tasks2_prepared_call", (DL_FUNC) &cin_tasks2_prepared_call, 6},
    {NULL, NULL, 0}
};
void attribute_visible R_init_vmar_cinestart(DllInfo *dll) {
    R_registerRoutines(dll, methods, call_methods, NULL, NULL);
    R_useDynamicSymbols(dll, FALSE);
    R_forceSymbols(dll, TRUE);
}
