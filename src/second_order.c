#include <vmar_cinestart/cinestart.h>
#include <vmar_geoalgspa/spatial.h>
#include <vmar_numalg/numalg.h>
#include "fk_internal.h"
#include "prepared_internal.h"
#include <math.h>
#include <string.h>
#define M VMAR_CIN_MAX_BODIES
static int finite_values(const double *x,size_t n){for(size_t i=0;i<n;i++)if(!isfinite(x[i]))return 0;return 1;}
static vmar_cin_status fail(vmar_cin_second_detail *d,size_t i,int g,int na,vmar_cin_status s){*d=(vmar_cin_second_detail){i,g,na};return s;}
static vmar_na_status axpy(size_t n,double k,const double *x,const double *y,double *z){double w[6];return vmar_na_axpy(k,(vmar_na_vec){x,n,1,n},(vmar_na_vec){y,n,1,n},(vmar_na_vec_mut){z,n,1,n},(vmar_na_workspace){w,6});}
static vmar_na_status scale6(double k,const double *x,double *z){double w[6];return vmar_na_scale_vec(k,(vmar_na_vec){x,6,1,6},(vmar_na_vec_mut){z,6,1,6},(vmar_na_workspace){w,6});}
static vmar_cin_status motion2_topology(const vmar_cin_body *b,size_t n,const double *axes,const vmar_geo_se3 *home,const size_t *order,const size_t *offset,const vmar_cin_dimensions *dim,const double *q,size_t qc,const double *v,size_t vc,const double *a,size_t alc,vmar_cin_motion2_state *out,size_t oc,vmar_cin_second_detail *d){
 if(!d)return VMAR_CIN_ARGUMENT;
 *d=(vmar_cin_second_detail){SIZE_MAX,0,0};
 if(!b||!axes||!home||!order||!offset||!dim||!out||!n||(!q&&qc)||(!v&&vc)||(!a&&alc))return VMAR_CIN_ARGUMENT;
 if(n>M||qc>=M||oc<n)return VMAR_CIN_CAPACITY;
 if(vc!=qc||alc!=qc||dim->nq!=qc||dim->nv!=qc)return VMAR_CIN_ARGUMENT;
 if(!finite_values(v,vc)||!finite_values(a,alc)||!finite_values(q,qc))return VMAR_CIN_NONFINITE;
 vmar_cin_motion2_state z[M];memset(z,0,sizeof z);
 vmar_geo_se3 pose[M];vmar_cin_fk_detail fd;
 vmar_cin_status s=vmar_cin_fk_topology(b,n,axes,3*n,home,n,q,qc,order,offset,dim,pose,M,&fd);
 if(s)return fail(d,fd.body,fd.geo,0,s);
 for(size_t i=0;i<n;i++)z[i].pose=pose[i];
 for(size_t j=1;j<n;j++){
  size_t i=order[j],p=b[i].parent,k=offset[i];vmar_geo_se3 rel,x;int gi=0;
  /* Recompute local edge from home, avoiding subtraction of large world translations. */
  s=vmar_cin_joint_pose(b[i].kind,axes+3*i,k==SIZE_MAX?0.:q[k],home+i,&rel,&gi);
  if(s)return fail(d,i,gi,0,s);
  vmar_geo_status g=vmar_geo_se3_inverse(&rel,&x);
  double pv[6],pa[6],pc[6],axis[6],jv[6],cv[6],tmp[6],tmp2[6];
  if(!g)g=vmar_geo_spatial_motion(&x,z[p].velocity,pv);
  if(!g)g=vmar_geo_spatial_motion(&x,z[p].acceleration,pa);
  if(!g)g=vmar_geo_spatial_motion(&x,z[p].bias,pc);
  if(g)return fail(d,i,(int)g,0,VMAR_CIN_GEO);
  if(k==SIZE_MAX){memcpy(z[i].velocity,pv,sizeof pv);memcpy(z[i].acceleration,pa,sizeof pa);memcpy(z[i].bias,pc,sizeof pc);continue;}
  s=vmar_cin_joint_twist(b[i].kind,axes+3*i,1.,axis);if(s)return fail(d,i,0,0,s);
  vmar_na_status na=scale6(v[k],axis,jv);
  if(!na)na=axpy(6,1.,jv,pv,z[i].velocity);
  if(na)return fail(d,i,0,(int)na,VMAR_CIN_NUMALG);
  g=vmar_geo_spatial_cross_motion(z[i].velocity,jv,cv);if(g)return fail(d,i,(int)g,0,VMAR_CIN_GEO);
  na=axpy(6,a[k],axis,pa,tmp);
  if(!na)na=axpy(6,1.,cv,tmp,tmp2);
  if(!na)na=axpy(6,1.,cv,pc,z[i].bias);
  if(na)return fail(d,i,0,(int)na,VMAR_CIN_NUMALG);
  memcpy(z[i].acceleration,tmp2,sizeof tmp2);
 }
 memcpy(out,z,n*sizeof *out);return VMAR_CIN_OK;
}
vmar_cin_status vmar_cin_motion2(const vmar_cin_body *b,size_t n,const double *axes,size_t ac,const vmar_geo_se3 *home,size_t hc,const double *q,size_t qc,const double *v,size_t vc,const double *a,size_t alc,vmar_cin_motion2_state *out,size_t oc,vmar_cin_second_detail *d){
 if(!d)return VMAR_CIN_ARGUMENT;
 *d=(vmar_cin_second_detail){SIZE_MAX,0,0};
 if(!b||!axes||!home||!out||!n||(!q&&qc)||(!v&&vc)||(!a&&alc))return VMAR_CIN_ARGUMENT;
 if(n>M||qc>=M||oc<n)return VMAR_CIN_CAPACITY;
 if(vc!=qc||alc!=qc||ac!=3*n||hc!=n)return VMAR_CIN_ARGUMENT;
 size_t order[M],offset[M];vmar_cin_dimensions dim;
 vmar_cin_status s=vmar_cin_topology(b,n,order,offset,M,&dim);if(s)return s;
 return motion2_topology(b,n,axes,home,order,offset,&dim,q,qc,v,vc,a,alc,out,oc,d);
}

vmar_cin_status vmar_cin_motion2_prepared(const vmar_cin_prepared_model *m,const double *q,size_t qc,const double *v,size_t vc,const double *a,size_t ac,vmar_cin_motion2_state *out,size_t oc,vmar_cin_prepared_detail *pd){
 if(!pd)return VMAR_CIN_ARGUMENT;
 *pd=(vmar_cin_prepared_detail){SIZE_MAX,0,0};
 if(!vmar_cin_prepared_valid(m)||!out||(!q&&qc)||(!v&&vc)||(!a&&ac))return VMAR_CIN_ARGUMENT;
 vmar_cin_second_detail d;vmar_cin_status s=motion2_topology(m->bodies,m->n,m->axes,m->home,m->order,m->offset,&m->dim,q,qc,v,vc,a,ac,out,oc,&d);
 pd->body=d.body;pd->geo=d.geo;pd->numalg=d.numalg;
 return s;
}

vmar_cin_status vmar_cin_tasks2_prepared(const vmar_cin_prepared_model *m,const double *q,size_t qc,const double *v,size_t vc,const double *a,size_t ac,const vmar_cin_task_point *tasks,size_t nt,vmar_cin_task_state *out,size_t oc,vmar_cin_prepared_detail *pd){
 if(!pd)return VMAR_CIN_ARGUMENT;
 *pd=(vmar_cin_prepared_detail){SIZE_MAX,0,0};
 if(!vmar_cin_prepared_valid(m)||!out||(!tasks&&nt)||(!q&&qc)||(!v&&vc)||(!a&&ac))return VMAR_CIN_ARGUMENT;
 if(nt>VMAR_CIN_MAX_TASKS||oc<nt)return VMAR_CIN_CAPACITY;
 vmar_cin_motion2_state state[M];vmar_cin_prepared_detail d;
 vmar_cin_status s=vmar_cin_motion2_prepared(m,q,qc,v,vc,a,ac,state,m->n,&d);
 if(s){*pd=d;return s;}
 vmar_cin_task_state z[VMAR_CIN_MAX_TASKS];
 for(size_t i=0;i<nt;i++){
  if(tasks[i].body>=m->n){pd->body=tasks[i].body;return VMAR_CIN_ARGUMENT;}
  if(!finite_values(tasks[i].point,3)){pd->body=tasks[i].body;return VMAR_CIN_NONFINITE;}
  const vmar_cin_motion2_state *st=state+tasks[i].body;vmar_cin_second_detail sd;
  s=vmar_cin_point(&st->pose,tasks[i].point,z[i].position,&pd->geo);
  if(s){pd->body=tasks[i].body;return s;}
  double motion[6];
  s=vmar_cin_point_acceleration(&st->pose,st->velocity,st->acceleration,tasks[i].point,motion,&sd);
  if(s){pd->body=tasks[i].body;pd->geo=sd.geo;pd->numalg=sd.numalg;return s;}
  memcpy(z[i].velocity,motion,3*sizeof(double));memcpy(z[i].acceleration,motion+3,3*sizeof(double));
  s=vmar_cin_point_acceleration(&st->pose,st->velocity,st->bias,tasks[i].point,motion,&sd);
  if(s){pd->body=tasks[i].body;pd->geo=sd.geo;pd->numalg=sd.numalg;return s;}
  memcpy(z[i].bias,motion+3,3*sizeof(double));
 }
 memcpy(out,z,nt*sizeof *out);return VMAR_CIN_OK;
}
/* Reuse spatial cross operator for a 3D cross product (angular block). */
static vmar_geo_status cross3(const double *a,const double *b,double *out){double x[6]={a[0],a[1],a[2],0,0,0},y[6]={b[0],b[1],b[2],0,0,0},z[6];vmar_geo_status g=vmar_geo_spatial_cross_motion(x,y,z);if(!g)memcpy(out,z,3*sizeof(double));return g;}
static vmar_na_status rotate(const vmar_geo_se3 *t,const double *v,double *out){double w[3];return vmar_na_gemv((vmar_na_mat){t->rotation.data,3,3,3,1,9},(vmar_na_vec){v,3,1,3},(vmar_na_vec_mut){out,3,1,3},(vmar_na_workspace){w,3});}
vmar_cin_status vmar_cin_point_acceleration(const vmar_geo_se3 *pose,const double v[6],const double a[6],const double p[3],double out[6],vmar_cin_second_detail *d){
 if(!d)return VMAR_CIN_ARGUMENT;
 *d=(vmar_cin_second_detail){SIZE_MAX,0,0};
 if(!pose||!v||!a||!p||!out)return VMAR_CIN_ARGUMENT;
 if(!finite_values(v,6)||!finite_values(a,6)||!finite_values(p,3))return VMAR_CIN_NONFINITE;
 /* Validate the pose without using translation in the velocity computation. */
 vmar_geo_se3 inv;vmar_geo_status g=vmar_geo_se3_inverse(pose,&inv);
 double wp[3],wu[3],ap[3],wwp[3],u[3],tmp[3],tmp2[3],acc[3],z[6];
 if(!g)g=cross3(v,p,wp);
 if(!g)g=cross3(v,v+3,wu);
 if(!g)g=cross3(a,p,ap);
 if(!g)g=cross3(v,wp,wwp);
 if(g)return fail(d,SIZE_MAX,(int)g,0,VMAR_CIN_GEO);
 vmar_na_status na=axpy(3,1.,wp,v+3,u);
 if(!na)na=axpy(3,1.,wu,a+3,tmp);
 if(!na)na=axpy(3,1.,ap,tmp,tmp2);
 if(!na)na=axpy(3,1.,wwp,tmp2,acc);
 if(!na)na=rotate(pose,u,z);
 if(!na)na=rotate(pose,acc,z+3);
 if(na)return fail(d,SIZE_MAX,0,(int)na,VMAR_CIN_NUMALG);
 memcpy(out,z,sizeof z);return VMAR_CIN_OK;
}
static int unpack(const double *x,vmar_geo_se3 *t){for(int i=12;i<14;i++)if(!isfinite(x[i])||x[i]<1.||x[i]>4294967295.||trunc(x[i])!=x[i])return 0;memcpy(t->rotation.data,x,9*sizeof(double));memcpy(t->translation,x+9,3*sizeof(double));t->to_frame=(uint32_t)x[12];t->from_frame=(uint32_t)x[13];return 1;}
static void pack(const vmar_cin_motion2_state *s,double *x){memcpy(x,s->pose.rotation.data,9*sizeof(double));memcpy(x+9,s->pose.translation,3*sizeof(double));x[12]=s->pose.to_frame;x[13]=s->pose.from_frame;memcpy(x+14,s->velocity,6*sizeof(double));memcpy(x+20,s->acceleration,6*sizeof(double));memcpy(x+26,s->bias,6*sizeof(double));}
void vmar_cin_motion2_bridge(int *n,int *f,int *par,int *k,double *axes,int *ac,double *home,int *hc,double *q,int *qc,double *v,int *vc,double *a,int *alc,double *out,int *oc,int *body,int *geo,int *na,int *status){
 if(!status)return;
 *status=VMAR_CIN_ARGUMENT;
 if(!n||!ac||!hc||!qc||!vc||!alc||!oc||!body||!geo||!na)return;
 *body=-1;*geo=0;*na=0;
 if(*n<=0||*qc<0||*vc<0||*alc<0||*oc<0||!f||!par||!k||!axes||!home||!out||(!q&&*qc)||(!v&&*vc)||(!a&&*alc))return;
 if(*n>(int)M||*qc>=(int)M||*oc<32*(*n)){*status=VMAR_CIN_CAPACITY;return;}
 if(*ac!=3*(*n)||*hc!=14*(*n)||*vc!=*qc||*alc!=*qc)return;
 vmar_cin_body b[M];vmar_geo_se3 h[M];vmar_cin_motion2_state z[M];vmar_cin_second_detail d;
 for(int i=0;i<*n;i++){if(f[i]<=0||par[i]<-1||k[i]<0||k[i]>2||!unpack(home+14*i,h+i)){*body=i;return;}b[i]=(vmar_cin_body){(uint32_t)f[i],par[i]<0?SIZE_MAX:(size_t)par[i],(vmar_cin_kind)k[i]};}
 *status=vmar_cin_motion2(b,(size_t)*n,axes,(size_t)*ac,h,(size_t)*n,q,(size_t)*qc,v,(size_t)*vc,a,(size_t)*alc,z,(size_t)*n,&d);
 *body=d.body==SIZE_MAX?-1:(int)d.body;*geo=d.geo;*na=d.numalg;
 if(!*status)for(int i=0;i<*n;i++)pack(z+i,out+32*i);
}
void vmar_cin_point_acceleration_bridge(double *pose,double *v,double *a,double *p,double *out,int *geo,int *na,int *status){if(!status)return;*status=VMAR_CIN_ARGUMENT;if(!pose||!geo||!na)return;*geo=0;*na=0;vmar_geo_se3 t;if(!unpack(pose,&t))return;vmar_cin_second_detail d;*status=vmar_cin_point_acceleration(&t,v,a,p,out,&d);*geo=d.geo;*na=d.numalg;}
