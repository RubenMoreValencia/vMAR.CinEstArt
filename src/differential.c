#include <vmar_cinestart/cinestart.h>
#include <vmar_geoalgspa/spatial.h>
#include <vmar_numalg/numalg.h>
#include <math.h>
#include <string.h>
#define M VMAR_CIN_MAX_BODIES
static vmar_cin_status err(vmar_cin_fk_detail *d,size_t i,int g,vmar_cin_status s){d->body=i;d->geo=g;return s;}
static int finite_vec(const double *a,size_t n){for(size_t i=0;i<n;i++)if(!isfinite(a[i]))return 0;return 1;}
static vmar_cin_status prepare(const vmar_cin_body *b,size_t n,const double *a,size_t ac,const vmar_geo_se3 *h,size_t hc,const double *q,size_t qc,vmar_geo_se3 *pose,size_t *order,size_t *offset,vmar_cin_fk_detail *d){
 vmar_cin_status s=vmar_cin_fk(b,n,a,ac,h,hc,q,qc,pose,M,d);if(s)return s;
 vmar_cin_dimensions dim;return vmar_cin_topology(b,n,order,offset,M,&dim);
}
/* S_j in current child frame (right perturbation); constant for exp(q S_j). */
static vmar_cin_status local_axis(const vmar_cin_body *b,const double *a,size_t i,double s[6]){return vmar_cin_joint_twist(b[i].kind,a+3*i,b[i].kind==VMAR_CIN_FIXED?0.:1.,s);}
static vmar_cin_status product(const double *a,size_t nr,size_t inner,const double *b,size_t nc,double *out,double *work){
 if(!nr||!nc)return VMAR_CIN_OK;
 if(!inner){memset(out,0,nr*nc*sizeof(double));return VMAR_CIN_OK;}
 return vmar_na_gemm((vmar_na_mat){a,nr,inner,inner,1,nr*inner},(vmar_na_mat){b,inner,nc,nc,1,inner*nc},(vmar_na_mat_mut){out,nr,nc,nc,1,nr*nc},(vmar_na_workspace){work,nr*nc})==VMAR_NA_OK?VMAR_CIN_OK:VMAR_CIN_NUMALG;
}
vmar_cin_status vmar_cin_jacobians(const vmar_cin_body *b,size_t n,const double *a,size_t ac,const vmar_geo_se3 *h,size_t hc,const double *q,size_t qc,size_t target,const double p[3],double *out,size_t oc,vmar_cin_fk_detail *d){
 if(!d)return VMAR_CIN_ARGUMENT;
 *d=(vmar_cin_fk_detail){SIZE_MAX,0};
 if(!p||!n||target>=n||(!out&&qc))return VMAR_CIN_ARGUMENT;
 if(n>M||qc>=M||oc<15*qc)return VMAR_CIN_CAPACITY;
 if(!finite_vec(p,3))return VMAR_CIN_NONFINITE;
 vmar_geo_se3 pose[M],inv,rel;size_t order[M],offset[M];
 vmar_cin_status s=prepare(b,n,a,ac,h,hc,q,qc,pose,order,offset,d);if(s)return s;
 double stage[15*M]={0},geom[18],work[3*M];
 vmar_geo_status g=vmar_geo_se3_inverse(pose+target,&inv);
 if(g)return err(d,target,(int)g,VMAR_CIN_GEO);
 for(size_t i=target;i!=SIZE_MAX;i=b[i].parent){
  if(offset[i]==SIZE_MAX)continue;
  double axis[6],jb[6],js[6];s=local_axis(b,a,i,axis);if(s)return err(d,i,0,s);
  g=vmar_geo_se3_compose(&inv,pose+i,&rel);
  if(!g)g=vmar_geo_spatial_motion(&rel,axis,jb);
  if(!g)g=vmar_geo_spatial_motion(pose+i,axis,js);
  if(g)return err(d,i,(int)g,VMAR_CIN_GEO);
  for(size_t j=0;j<6;j++){stage[(3+j)*qc+offset[i]]=jb[j];stage[(9+j)*qc+offset[i]]=js[j];}
 }
 /* GeoAlgSpa point differential is AD-backed; right perturbation of T_Wi. */
 g=vmar_geo_point_jacobian(pose+target,p,1,geom);if(g)return err(d,target,(int)g,VMAR_CIN_GEO);
 if(qc){s=product(geom,3,6,stage+3*qc,qc,stage,work);if(s)return err(d,target,0,s);memcpy(out,stage,15*qc*sizeof(double));}
 return VMAR_CIN_OK;
}
vmar_cin_status vmar_cin_tangents(const vmar_cin_body *b,size_t n,const double *a,size_t ac,const vmar_geo_se3 *h,size_t hc,const double *q,size_t qc,size_t target,const double p[3],const double *dirs,size_t dc,size_t nd,double *out,size_t oc,vmar_cin_fk_detail *d){
 if(!d)return VMAR_CIN_ARGUMENT;
 *d=(vmar_cin_fk_detail){SIZE_MAX,0};
 if(!out||!nd||(!dirs&&dc))return VMAR_CIN_ARGUMENT;
 if(qc>=M||nd>VMAR_CIN_MAX_DIRECTIONS||oc<15*nd)return VMAR_CIN_CAPACITY;
 if(dc!=qc*nd)return VMAR_CIN_ARGUMENT;
 if(!finite_vec(dirs,dc))return VMAR_CIN_NONFINITE;
 double j[15*M],stage[15*VMAR_CIN_MAX_DIRECTIONS],work[15*VMAR_CIN_MAX_DIRECTIONS];
 vmar_cin_status s=vmar_cin_jacobians(b,n,a,ac,h,hc,q,qc,target,p,j,15*M,d);if(s)return s;
 s=product(j,15,qc,dirs,nd,stage,work);if(s)return err(d,target,0,s);
 memcpy(out,stage,15*nd*sizeof(double));return VMAR_CIN_OK;
}
vmar_cin_status vmar_cin_velocities(const vmar_cin_body *b,size_t n,const double *a,size_t ac,const vmar_geo_se3 *h,size_t hc,const double *q,size_t qc,const double *v,size_t vc,double *out,size_t oc,vmar_cin_fk_detail *d){
 if(!d)return VMAR_CIN_ARGUMENT;
 *d=(vmar_cin_fk_detail){SIZE_MAX,0};
 if(!out||!n||(!v&&vc))return VMAR_CIN_ARGUMENT;
 if(n>M||qc>=M||oc<12*n)return VMAR_CIN_CAPACITY;
 if(vc!=qc)return VMAR_CIN_ARGUMENT;
 if(!finite_vec(v,vc))return VMAR_CIN_NONFINITE;
 vmar_geo_se3 pose[M];size_t order[M],offset[M];double stage[12*M]={0};
 vmar_cin_status s=prepare(b,n,a,ac,h,hc,q,qc,pose,order,offset,d);if(s)return s;
 for(size_t j=1;j<n;j++){
  size_t i=order[j];double *dst=stage+12*i,*parent=stage+12*b[i].parent+6;
  if(offset[i]==SIZE_MAX)memcpy(dst+6,parent,6*sizeof(double));
  else {
   double axis[6],spatial[6],work[6];s=local_axis(b,a,i,axis);if(s)return err(d,i,0,s);
   vmar_geo_status g=vmar_geo_spatial_motion(pose+i,axis,spatial);if(g)return err(d,i,(int)g,VMAR_CIN_GEO);
   if(vmar_na_axpy(v[offset[i]],(vmar_na_vec){spatial,6,1,6},(vmar_na_vec){parent,6,1,6},(vmar_na_vec_mut){dst+6,6,1,6},(vmar_na_workspace){work,6})!=VMAR_NA_OK)return err(d,i,0,VMAR_CIN_NUMALG);
  }
  vmar_geo_se3 inv;vmar_geo_status g=vmar_geo_se3_inverse(pose+i,&inv);
  if(!g)g=vmar_geo_spatial_motion(&inv,dst+6,dst);
  if(g)return err(d,i,(int)g,VMAR_CIN_GEO);
 }
 memcpy(out,stage,12*n*sizeof(double));return VMAR_CIN_OK;
}
int vmar_cin_diff_flat(int op,int n,const int *f,const int *par,const int *k,const double *a,int ac,const double *h,int hc,const double *q,int qc,int target,const double *p,int pc,const double *dirs,int dc,int nd,double *out,int oc,int *bad,int *geo){
 if(!bad||!geo)return VMAR_CIN_ARGUMENT;
 *bad=-1;*geo=0;
 if(n<=0||!f||!par||!k||!a||!h||qc<0||dc<0||oc<0||(!q&&qc)||(!dirs&&dc))return VMAR_CIN_ARGUMENT;
 if(n>(int)M||qc>=(int)M)return VMAR_CIN_CAPACITY;
 if(ac!=3*n||hc!=14*n)return VMAR_CIN_ARGUMENT;
 if(op==1){if(target<0||pc!=3||!p||dc||nd)return VMAR_CIN_ARGUMENT;}
 else if(op==2){if(target<0||pc!=3||!p||nd<=0)return VMAR_CIN_ARGUMENT;}
 else if(op==3){if(target!=-1||pc||nd!=1)return VMAR_CIN_ARGUMENT;}
 else return VMAR_CIN_ARGUMENT;
 vmar_cin_body b[M];vmar_geo_se3 home[M];vmar_cin_fk_detail d={SIZE_MAX,0};
 for(int i=0;i<n;i++){
  const double *x=h+14*i;
  if(f[i]<=0||par[i]<-1||k[i]<0||k[i]>2){*bad=i;return VMAR_CIN_ARGUMENT;}
  for(int j=12;j<14;j++)if(!isfinite(x[j])||x[j]<1.||x[j]>4294967295.||trunc(x[j])!=x[j]){*bad=i;return VMAR_CIN_ARGUMENT;}
  b[i]=(vmar_cin_body){(uint32_t)f[i],par[i]<0?SIZE_MAX:(size_t)par[i],(vmar_cin_kind)k[i]};
  memcpy(home[i].rotation.data,x,9*sizeof(double));memcpy(home[i].translation,x+9,3*sizeof(double));home[i].to_frame=(uint32_t)x[12];home[i].from_frame=(uint32_t)x[13];
 }
 vmar_cin_status s;
 if(op==1)s=vmar_cin_jacobians(b,(size_t)n,a,(size_t)ac,home,(size_t)n,q,(size_t)qc,(size_t)target,p,out,(size_t)oc,&d);
 else if(op==2)s=vmar_cin_tangents(b,(size_t)n,a,(size_t)ac,home,(size_t)n,q,(size_t)qc,(size_t)target,p,dirs,(size_t)dc,(size_t)nd,out,(size_t)oc,&d);
 else s=vmar_cin_velocities(b,(size_t)n,a,(size_t)ac,home,(size_t)n,q,(size_t)qc,dirs,(size_t)dc,out,(size_t)oc,&d);
 *bad=d.body==SIZE_MAX?-1:(int)d.body;*geo=d.geo;return s;
}
void vmar_cin_diff_bridge(int *op,int *n,int *f,int *par,int *k,double *a,int *ac,double *h,int *hc,double *q,int *qc,int *target,double *p,int *pc,double *dirs,int *dc,int *nd,double *out,int *oc,int *bad,int *geo,int *status){*status=vmar_cin_diff_flat(*op,*n,f,par,k,a,*ac,h,*hc,q,*qc,*target,p,*pc,dirs,*dc,*nd,out,*oc,bad,geo);}
