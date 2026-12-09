#include <vmar_cinestart/ik.h>
#include <vmar_numalg/factorization.h>
#include <vmar_numalg/linear.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
typedef struct {const vmar_cin_body *b;size_t n;const double *axes;const vmar_geo_se3 *home;size_t target,qc;unsigned mask;const double *p,*goal;const vmar_geo_so3 *R;vmar_cin_fk_detail *detail;int na;} model;
static vmar_na_mat mat(const double *p,size_t m,size_t n){return (vmar_na_mat){p,m,n,n,1,m*n};}
static vmar_na_mat_mut mut(double *p,size_t m,size_t n){return (vmar_na_mat_mut){p,m,n,n,1,m*n};}
/* d log(Exp(-delta_body) Rerr) = -Jl(log Rerr)^-1 delta_body.
 * Solve using NumAlg LU, never invert a matrix by a new math engine. */
static vmar_cin_status orient_jac(model *c,const double *e,const double *j,double *out){
 double l[9],lu[9];size_t ix[3],wc,ic;vmar_geo_status g=vmar_geo_lie_jacobian(VMAR_GEO_SO3,e,3,0,l,9);if(g){c->detail->geo=(int)g;c->detail->body=c->target;return VMAR_CIN_GEO;}
 c->na=vmar_nab_workspace_required(3,3,c->qc,&wc,&ic);if(c->na)return VMAR_CIN_NUMALG;
 double *work=malloc(wc*sizeof(double));size_t *idx=malloc(ic*sizeof(size_t));if(!work||!idx){free(work);free(idx);return VMAR_CIN_CAPACITY;}
 vmar_na_work w={{work,wc},idx,ic};c->na=vmar_nab_lu(mat(l,3,3),mut(lu,3,3),(vmar_na_perm_mut){ix,3,3},w);
 if(!c->na)c->na=vmar_nab_lu_solve(mat(lu,3,3),(vmar_na_perm){ix,3,3},mat(j,3,c->qc),mut(out,3,c->qc),w);
 free(work);free(idx);return c->na?VMAR_CIN_NUMALG:VMAR_CIN_OK;
}
static vmar_cin_status residual(void *ctx,const double *q,double *e,double *j){
 model *c=ctx;vmar_geo_se3 poses[VMAR_CIN_MAX_BODIES];double xyz[3],all[15*255];size_t row=0;int g=0;
 vmar_cin_status s=vmar_cin_fk(c->b,c->n,c->axes,3*c->n,c->home,c->n,q,c->qc,poses,c->n,c->detail);if(s)return s;
 if(j&&c->qc){s=vmar_cin_jacobians(c->b,c->n,c->axes,3*c->n,c->home,c->n,q,c->qc,c->target,c->p,all,15*c->qc,c->detail);if(s)return s;}
 if(c->mask&7u){s=vmar_cin_point(poses+c->target,c->p,xyz,&g);if(s){c->detail->geo=g;c->detail->body=c->target;return s;}for(size_t i=0;i<3;i++)if(c->mask&(1u<<i)){e[row]=c->goal[i]-xyz[i];if(j&&c->qc)memcpy(j+row*c->qc,all+i*c->qc,c->qc*sizeof(double));row++;}}
 if(c->mask&8u){vmar_geo_so3 inv,rel;vmar_geo_status gs=vmar_geo_so3_inverse(&poses[c->target].rotation,&inv);if(!gs)gs=vmar_geo_so3_compose(&inv,c->R,&rel);if(!gs)gs=vmar_geo_so3_log(&rel,e+row);if(gs){c->detail->geo=(int)gs;c->detail->body=c->target;return VMAR_CIN_GEO;}if(j&&c->qc)return orient_jac(c,e+row,all+3*c->qc,j+row*c->qc);}
 return VMAR_CIN_OK;
}
vmar_cin_status vmar_cin_ik(const vmar_cin_body *b,size_t n,const double *axes,size_t ac,const vmar_geo_se3 *home,size_t hc,size_t target,unsigned mask,const double p[3],const double goal[3],const vmar_geo_so3 *R,const double *q0,size_t qc,const double *lo,const double *hi,const double *ts,size_t m,const double *qs,const double *posture,const double cfg[14],double *out,size_t oc,vmar_cin_fk_detail *detail,int *na){
 if(!detail||!na)return VMAR_CIN_ARGUMENT;*detail=(vmar_cin_fk_detail){SIZE_MAX,0};*na=0;
 if(!b||!axes||!home||!p||!goal||!n||n>256||ac!=3*n||hc!=n||target>=n||!mask||mask>15||qc>255)return VMAR_CIN_ARGUMENT;
 size_t rows=(size_t)((mask&1)!=0)+(size_t)((mask&2)!=0)+(size_t)((mask&4)!=0)+((mask&8)?3u:0u);if(m!=rows)return VMAR_CIN_ARGUMENT;
 for(size_t i=0;i<3;i++)if(!isfinite(p[i])||!isfinite(goal[i]))return VMAR_CIN_NONFINITE;
 if(mask&8){if(!R)return VMAR_CIN_ARGUMENT;vmar_geo_status g=vmar_geo_rotation_check(R,1e-12);if(g){detail->geo=(int)g;return VMAR_CIN_GEO;}}
 model c={b,n,axes,home,target,qc,mask,p,goal,R,detail,0};vmar_cin_status s=vmar_cin_inverse(m,qc,residual,&c,q0,lo,hi,ts,qs,posture,cfg,out,oc,na);if(s&&c.na)*na=c.na;return s;
}
void vmar_cin_ik_bridge(int *n,int *frames,int *parents,int *kinds,double *axes,int *ac,double *home,int *hc,int *target,int *mask,double *task,int *taskc,double *params,int *pc,int *qc,double *ts,int *m,double *cfg,int *cc,double *out,int *oc,int *bad,int *geo,int *na,int *status){
 if(!status)return;*status=VMAR_CIN_ARGUMENT;
 if(!bad||!geo||!na)return;*bad=-1;*geo=0;*na=0;
 if(!n||!ac||!hc||!target||!mask||!taskc||!pc||!qc||!m||!cc||!oc||!frames||!parents||!kinds||!axes||!home||!task||!params||!ts||!cfg||!out||*n<1||*n>256||*target<0||*target>=*n||*mask<1||*mask>15||*ac!=3**n||*hc!=14**n||*taskc!=15||*qc<0||*qc>255||*pc!=5**qc||*m<1||*m>6||*cc!=14||*oc<0)return;
 vmar_cin_body b[256];vmar_geo_se3 h[256];vmar_geo_so3 R;
 for(int i=0;i<*n;i++){double *v=home+14*i;if(frames[i]<=0||parents[i]<-1||kinds[i]<0||kinds[i]>2){*bad=i;return;}for(int z=12;z<14;z++)if(!isfinite(v[z])||v[z]<1||v[z]>4294967295.||trunc(v[z])!=v[z]){*bad=i;return;}b[i]=(vmar_cin_body){(uint32_t)frames[i],parents[i]==-1?SIZE_MAX:(size_t)parents[i],(vmar_cin_kind)kinds[i]};memcpy(h[i].rotation.data,v,9*sizeof(double));memcpy(h[i].translation,v+9,3*sizeof(double));h[i].to_frame=(uint32_t)v[12];h[i].from_frame=(uint32_t)v[13];}
 memcpy(R.data,task+6,9*sizeof(double));vmar_cin_fk_detail d;
 *status=vmar_cin_ik(b,(size_t)*n,axes,(size_t)*ac,h,(size_t)*n,(size_t)*target,(unsigned)*mask,task,task+3,&R,params,(size_t)*qc,params+*qc,params+2**qc,ts,(size_t)*m,params+3**qc,params+4**qc,cfg,out,(size_t)*oc,&d,na);*bad=d.body==SIZE_MAX?-1:(int)d.body;*geo=d.geo;
}
