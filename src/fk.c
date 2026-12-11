#include <vmar_cinestart/fk.h>
#include <vmar_cinestart/cinestart.h>
#include "fk_internal.h"
#include <math.h>
#include <string.h>
static int exact_identity(const vmar_geo_se3 *p){
 for(size_t i=0;i<9;i++)if(p->rotation.data[i]!=(i%4==0?1.:0.))return 0;
 for(size_t i=0;i<3;i++)if(p->translation[i]!=0.)return 0;
 return 1;
}
static vmar_cin_status fail(vmar_cin_fk_detail *d,size_t i,int g,vmar_cin_status s){d->body=i;d->geo=g;return s;}
vmar_cin_status vmar_cin_fk_topology(const vmar_cin_body *b,size_t n,const double *axes,size_t ac,const vmar_geo_se3 *home,size_t hc,const double *q,size_t qc,const size_t *order,const size_t *offset,const vmar_cin_dimensions *dim,vmar_geo_se3 *out,size_t oc,vmar_cin_fk_detail *d){
 if(!d)return VMAR_CIN_ARGUMENT;
 *d=(vmar_cin_fk_detail){SIZE_MAX,0};
 if(!b||!axes||!home||!order||!offset||!dim||!out||!n||(!q&&qc))return VMAR_CIN_ARGUMENT;
 if(n>VMAR_CIN_MAX_BODIES||oc<n)return VMAR_CIN_CAPACITY;
 if(ac!=3*n||hc!=n)return VMAR_CIN_ARGUMENT;
 if(dim->root>=n||dim->nq!=dim->nv||qc!=dim->nq)return VMAR_CIN_ARGUMENT;
 vmar_geo_se3 stage[VMAR_CIN_MAX_BODIES];
 size_t r=dim->root;uint32_t world=home[r].to_frame;
 if(!world||home[r].from_frame!=b[r].frame)return fail(d,r,0,VMAR_CIN_TOPOLOGY);
 for(size_t j=0;j<n;j++)if(j!=r&&world==b[j].frame)return fail(d,r,0,VMAR_CIN_TOPOLOGY);
 for(size_t j=0;j<n;j++){
  if(j!=r&&(home[j].to_frame!=b[b[j].parent].frame||home[j].from_frame!=b[j].frame))return fail(d,j,0,VMAR_CIN_TOPOLOGY);
  for(size_t k=0;k<9;k++)if(!isfinite(home[j].rotation.data[k]))return fail(d,j,0,VMAR_CIN_NONFINITE);
  for(size_t k=0;k<3;k++)if(!isfinite(home[j].translation[k]))return fail(d,j,0,VMAR_CIN_NONFINITE);
 }
 if(world==b[r].frame&&!exact_identity(home+r))return fail(d,r,0,VMAR_CIN_TOPOLOGY);
 double xi[6];vmar_cin_status s=vmar_cin_joint_twist(VMAR_CIN_FIXED,axes+3*r,0.,xi);if(s)return fail(d,r,0,s);
 vmar_geo_se3 id;vmar_geo_status g=vmar_geo_se3_identity(b[r].frame,&id);
 if(g==VMAR_GEO_OK)g=vmar_geo_se3_compose(home+r,&id,stage+r);
 if(g!=VMAR_GEO_OK)return fail(d,r,(int)g,VMAR_CIN_GEO);
 for(size_t k=1;k<n;k++){
  size_t i=order[k];vmar_geo_se3 rel;int geo=0;
  s=vmar_cin_joint_pose(b[i].kind,axes+3*i,offset[i]==SIZE_MAX?0.:q[offset[i]],home+i,&rel,&geo);
  if(s)return fail(d,i,geo,s);
  g=vmar_geo_se3_compose(stage+b[i].parent,&rel,stage+i);
  if(g!=VMAR_GEO_OK)return fail(d,i,(int)g,VMAR_CIN_GEO);
 }
 memcpy(out,stage,n*sizeof *out);return VMAR_CIN_OK;
}
vmar_cin_status vmar_cin_fk(const vmar_cin_body *b,size_t n,const double *axes,size_t ac,const vmar_geo_se3 *home,size_t hc,const double *q,size_t qc,vmar_geo_se3 *out,size_t oc,vmar_cin_fk_detail *d){
 if(!d)return VMAR_CIN_ARGUMENT;
 *d=(vmar_cin_fk_detail){SIZE_MAX,0};
 if(!b||!axes||!home||!out||!n||(!q&&qc))return VMAR_CIN_ARGUMENT;
 if(n>VMAR_CIN_MAX_BODIES||oc<n)return VMAR_CIN_CAPACITY;
 if(ac!=3*n||hc!=n)return VMAR_CIN_ARGUMENT;
 size_t order[VMAR_CIN_MAX_BODIES],offset[VMAR_CIN_MAX_BODIES];vmar_cin_dimensions dim;
 vmar_cin_status s=vmar_cin_topology(b,n,order,offset,n,&dim);if(s)return s;
 return vmar_cin_fk_topology(b,n,axes,ac,home,hc,q,qc,order,offset,&dim,out,oc,d);
}
vmar_cin_status vmar_cin_relative(const vmar_geo_se3 *a,const vmar_geo_se3 *b,vmar_geo_se3 *out,int *geo){
 if(!a||!b||!out||!geo)return VMAR_CIN_ARGUMENT;
 vmar_geo_se3 inv,r;vmar_geo_status g=vmar_geo_se3_inverse(a,&inv);
 if(g==VMAR_GEO_OK)g=vmar_geo_se3_compose(&inv,b,&r);
 *geo=(int)g;if(g!=VMAR_GEO_OK)return VMAR_CIN_GEO;*out=r;return VMAR_CIN_OK;
}
vmar_cin_status vmar_cin_point(const vmar_geo_se3 *pose,const double p[3],double out[3],int *geo){
 if(!pose||!p||!out||!geo)return VMAR_CIN_ARGUMENT;
 double r[3];vmar_geo_status g=vmar_geo_se3_apply(pose,p,r);*geo=(int)g;
 if(g!=VMAR_GEO_OK)return VMAR_CIN_GEO;
 memcpy(out,r,sizeof r);return VMAR_CIN_OK;
}
static int unpack(const double *a,vmar_geo_se3 *p){
 if(!a||!p)return 0;
 for(int i=12;i<14;i++)if(!isfinite(a[i])||a[i]<1.||a[i]>4294967295.||trunc(a[i])!=a[i])return 0;
 memcpy(p->rotation.data,a,9*sizeof(double));memcpy(p->translation,a+9,3*sizeof(double));p->to_frame=(uint32_t)a[12];p->from_frame=(uint32_t)a[13];return 1;
}
static void pack(const vmar_geo_se3 *p,double *a){memcpy(a,p->rotation.data,9*sizeof(double));memcpy(a+9,p->translation,3*sizeof(double));a[12]=(double)p->to_frame;a[13]=(double)p->from_frame;}
int vmar_cin_fk_flat(int n,const int *frames,const int *parents,const int *kinds,const double *axes,int ac,const double *home,int hc,const double *q,int qc,double *out,int oc,int *failed_body,int *geo){
 if(!failed_body||!geo)return VMAR_CIN_ARGUMENT;
 *failed_body=-1;*geo=0;
 if(n<=0||!frames||!parents||!kinds||!axes||!home||!out||qc<0||(!q&&qc))return VMAR_CIN_ARGUMENT;
 if(n>(int)VMAR_CIN_MAX_BODIES||oc<14*n)return VMAR_CIN_CAPACITY;
 if(ac!=3*n||hc!=14*n)return VMAR_CIN_ARGUMENT;
 vmar_cin_body b[VMAR_CIN_MAX_BODIES];vmar_geo_se3 h[VMAR_CIN_MAX_BODIES],r[VMAR_CIN_MAX_BODIES];vmar_cin_fk_detail d;
 for(int i=0;i<n;i++){
  if(frames[i]<=0||parents[i]<-1||kinds[i]<0||kinds[i]>2||!unpack(home+14*i,h+i)){*failed_body=i;return VMAR_CIN_ARGUMENT;}
  b[i]=(vmar_cin_body){(uint32_t)frames[i],parents[i]==-1?SIZE_MAX:(size_t)parents[i],(vmar_cin_kind)kinds[i]};
 }
 int s=vmar_cin_fk(b,(size_t)n,axes,(size_t)ac,h,(size_t)n,q,(size_t)qc,r,(size_t)n,&d);
 *failed_body=d.body==SIZE_MAX?-1:(int)d.body;*geo=d.geo;
 if(s)return s;
 for(int i=0;i<n;i++)pack(r+i,out+14*i);
 return 0;
}
void vmar_cin_fk_bridge(int *n,int *frames,int *parents,int *kinds,double *axes,int *ac,double *home,int *hc,double *q,int *qc,double *out,int *oc,int *failed_body,int *geo,int *status){*status=vmar_cin_fk_flat(*n,frames,parents,kinds,axes,*ac,home,*hc,q,*qc,out,*oc,failed_body,geo);}
void vmar_cin_relative_bridge(double *a,double *b,double *out,int *status,int *geo){vmar_geo_se3 x,y,r;*geo=0;if(!unpack(a,&x)||!unpack(b,&y)){*status=VMAR_CIN_ARGUMENT;return;}*status=vmar_cin_relative(&x,&y,&r,geo);if(!*status)pack(&r,out);}
void vmar_cin_point_bridge(double *pose,double *p,double *out,int *status,int *geo){vmar_geo_se3 x;*geo=0;if(!unpack(pose,&x)){*status=VMAR_CIN_ARGUMENT;return;}*status=vmar_cin_point(&x,p,out,geo);}
