#include <vmar_cinestart/core.h>
#include <vmar_numalg/numalg.h>
#include <math.h>
#include <string.h>
vmar_cin_status vmar_cin_topology(const vmar_cin_body *b,size_t n,size_t *order,size_t *offset,size_t cap,vmar_cin_dimensions *dim){
 if(!b||!order||!offset||!dim||!n)return VMAR_CIN_ARGUMENT;
 if(n>VMAR_CIN_MAX_BODIES||cap<n)return VMAR_CIN_CAPACITY;
 size_t o[VMAR_CIN_MAX_BODIES],f[VMAR_CIN_MAX_BODIES],root=SIZE_MAX,k=0,m=0;
 unsigned char seen[VMAR_CIN_MAX_BODIES]={0};
 for(size_t i=0;i<n;i++){
  if(!b[i].frame||b[i].kind<VMAR_CIN_FIXED||b[i].kind>VMAR_CIN_PRISMATIC)return VMAR_CIN_ARGUMENT;
  for(size_t j=0;j<i;j++)if(b[i].frame==b[j].frame)return VMAR_CIN_TOPOLOGY;
  if(b[i].parent==SIZE_MAX){if(root!=SIZE_MAX||b[i].kind!=VMAR_CIN_FIXED)return VMAR_CIN_TOPOLOGY;root=i;}
  else if(b[i].parent>=n||b[i].parent==i)return VMAR_CIN_TOPOLOGY;
  f[i]=b[i].kind==VMAR_CIN_FIXED?SIZE_MAX:m++;
 }
 if(root==SIZE_MAX)return VMAR_CIN_TOPOLOGY;
 o[k++]=root;seen[root]=1;
 while(k<n){size_t old=k;for(size_t i=0;i<n;i++)if(!seen[i]&&seen[b[i].parent]){seen[i]=1;o[k++]=i;}if(k==old)return VMAR_CIN_TOPOLOGY;}
 memcpy(order,o,n*sizeof *o);memcpy(offset,f,n*sizeof *f);*dim=(vmar_cin_dimensions){root,m,m};return VMAR_CIN_OK;
}
vmar_cin_status vmar_cin_joint_twist(vmar_cin_kind kind,const double axis[3],double q,double out[6]){
 if(!axis||!out||kind<VMAR_CIN_FIXED||kind>VMAR_CIN_PRISMATIC)return VMAR_CIN_ARGUMENT;
 if(!isfinite(q))return VMAR_CIN_NONFINITE;
 for(size_t i=0;i<3;i++)if(!isfinite(axis[i]))return VMAR_CIN_NONFINITE;
 double t[6]={0},w[3],norm;
 if(kind==VMAR_CIN_FIXED){if(q!=0||axis[0]!=0||axis[1]!=0||axis[2]!=0)return VMAR_CIN_AXIS;}
 else {
  if(vmar_na_norm_l2((vmar_na_vec){axis,3,1,3},&norm)!=VMAR_NA_OK)return VMAR_CIN_NUMALG;
  if(fabs(norm-1.0)>1e-12)return VMAR_CIN_AXIS;
  if(vmar_na_scale_vec(q,(vmar_na_vec){axis,3,1,3},(vmar_na_vec_mut){t+(kind==VMAR_CIN_PRISMATIC?3:0),3,1,3},(vmar_na_workspace){w,3})!=VMAR_NA_OK)return VMAR_CIN_NUMALG;
 }
 memcpy(out,t,sizeof t);return VMAR_CIN_OK;
}
int vmar_cin_topology_flat(int n,const int *frames,const int *parents,const int *kinds,int *order,int *offset,int capacity,int meta[3]){
 if(n<=0||!frames||!parents||!kinds||!order||!offset||!meta)return VMAR_CIN_ARGUMENT;
 if(n>(int)VMAR_CIN_MAX_BODIES||capacity<n)return VMAR_CIN_CAPACITY;
 vmar_cin_body b[VMAR_CIN_MAX_BODIES];size_t o[VMAR_CIN_MAX_BODIES],f[VMAR_CIN_MAX_BODIES];vmar_cin_dimensions d;
 for(int i=0;i<n;i++){if(frames[i]<=0||parents[i]<-1||kinds[i]<0||kinds[i]>2)return VMAR_CIN_ARGUMENT;b[i]=(vmar_cin_body){(uint32_t)frames[i],parents[i]==-1?SIZE_MAX:(size_t)parents[i],(vmar_cin_kind)kinds[i]};}
 int s=vmar_cin_topology(b,(size_t)n,o,f,(size_t)n,&d);if(s)return s;
 for(int i=0;i<n;i++){order[i]=(int)o[i];offset[i]=f[i]==SIZE_MAX?-1:(int)f[i];}meta[0]=(int)d.root;meta[1]=(int)d.nq;meta[2]=(int)d.nv;return 0;
}
void vmar_cin_topology_bridge(int *n,int *frames,int *parents,int *kinds,int *order,int *offset,int *cap,int *meta,int *s){*s=vmar_cin_topology_flat(*n,frames,parents,kinds,order,offset,*cap,meta);}
void vmar_cin_twist_bridge(int *kind,double *axis,double *q,double *out,int *status){*status=vmar_cin_joint_twist((vmar_cin_kind)*kind,axis,*q,out);}
