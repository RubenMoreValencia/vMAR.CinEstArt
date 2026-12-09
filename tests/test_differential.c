#include <vmar_cinestart/cinestart.h>
#include <vmar_geoalgspa/integration.h>
#include <vmar_numalg/numalg.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
static int checks;
#define CK(x) do{++checks;if(!(x)){fprintf(stderr,"C differential failure line %d: %s\n",__LINE__,#x);return 1;}}while(0)
#define NEAR(a,b) CK(fabs((a)-(b))<=3e-10)
static vmar_geo_se3 pose(uint32_t to,uint32_t from,double x,double y,double z){return(vmar_geo_se3){.rotation={{1,0,0,0,1,0,0,0,1}},.translation={x,y,z},.to_frame=to,.from_frame=from};}
int main(void){
 vmar_cin_body b[4]={{30,2,1},{40,3,2},{20,3,1},{10,SIZE_MAX,0}};
 vmar_geo_se3 h[4]={pose(20,30,1.5,0,0),pose(10,40,0,2,0),pose(10,20,0,0,0),pose(10,10,0,0,0)};
 double a[12]={0,0,1,1,0,0,0,0,1,0,0,0},p[3]={1,0,0},q[3],j[45],dout[45],vel[48],v[3]={-.3,.7,.5};vmar_cin_fk_detail d;
 for(int i=-10;i<=10;i++)for(int k=-10;k<=10;k++){
  q[0]=i*.13;q[1]=.25;q[2]=k*.13;double u=q[2],w=q[0],s=sin(u+w),c=cos(u+w);
  CK(vmar_cin_jacobians(b,4,a,12,h,4,q,3,0,p,j,45,&d)==0);
  double expected[45]={0};expected[0]=-s;expected[2]=-1.5*sin(u)-s;expected[3]=c;expected[5]=1.5*cos(u)+c;
  expected[5*3]=1;expected[5*3+2]=1;expected[6*3+2]=1.5*sin(w);expected[7*3+2]=1.5*cos(w);
  expected[11*3]=1;expected[11*3+2]=1;expected[12*3]=1.5*sin(u);expected[13*3]=-1.5*cos(u);
  for(size_t m=0;m<45;m++)NEAR(j[m],expected[m]);
  for(size_t m=0;m<15;m++)CK(j[3*m+1]==0.);
  CK(vmar_cin_tangents(b,4,a,12,h,4,q,3,0,p,v,3,1,dout,15,&d)==0);
  for(size_t m=0;m<15;m++)NEAR(dout[m],expected[3*m]*v[0]+expected[3*m+1]*v[1]+expected[3*m+2]*v[2]);
  CK(vmar_cin_velocities(b,4,a,12,h,4,q,3,v,3,vel,48,&d)==0);
  for(size_t m=0;m<12;m++)NEAR(vel[m],dout[m+3]);
  for(size_t m=0;m<12;m++)NEAR(vel[12+m],m==3||m==9?v[1]:0.);
  for(size_t m=0;m<12;m++)CK(vel[36+m]==0.);
  /* Independent GeoAlgSpa chain AD: factor-local directions and Jgeom B. */
  vmar_geo_se3 rel[2];int g=0;
  CK(vmar_cin_joint_pose(b[2].kind,a+6,u,h+2,rel,&g)==0);
  CK(vmar_cin_joint_pose(b[0].kind,a,w,h,rel+1,&g)==0);
  double geom[36],B[36]={0},jj[9],work[9],dirs[45]={0},z[12];B[2*3+2]=1;B[8*3]=1;dirs[0*15+8]=1;dirs[2*15+2]=1;
  CK(vmar_geo_chain_jacobian(rel,2,p,geom,36)==0);
  CK(vmar_na_gemm((vmar_na_mat){geom,3,12,12,1,36},(vmar_na_mat){B,12,3,3,1,36},(vmar_na_mat_mut){jj,3,3,3,1,9},(vmar_na_workspace){work,9})==VMAR_NA_OK);
  CK(vmar_geo_chain_tangents(rel,2,p,3,dirs,45,z,12)==0);
  for(size_t r=0;r<3;r++)for(size_t c0=0;c0<3;c0++){NEAR(j[r*3+c0],jj[r*3+c0]);NEAR(j[r*3+c0],z[3*(c0+1)+r]);}
 }
 /* 256 bodies, all prismatic, no 16-factor truncation. */
 vmar_cin_body cb[256];vmar_geo_se3 ch[256];double ca[768]={0},cq[255],cv[255],cj[15*255],vv[12*256],D[255*32],dt[15*32];
 for(size_t i=0;i<256;i++){cb[i]=(vmar_cin_body){(uint32_t)i+1,i?i-1:SIZE_MAX,i?2:0};ch[i]=pose(i?(uint32_t)i:1,(uint32_t)i+1,i?.02:0,0,0);if(i){ca[3*i]=1;cq[i-1]=.01;cv[i-1]=.125;}}
 for(size_t n=16;n<=256;n*=2){size_t m=n-1;CK(vmar_cin_jacobians(cb,n,ca,3*n,ch,n,cq,m,n-1,p,cj,15*m,&d)==0);for(size_t r=0;r<15;r++)for(size_t col=0;col<m;col++)NEAR(cj[r*m+col],r==0||r==6||r==12?1.:0.);
 CK(vmar_cin_velocities(cb,n,ca,3*n,ch,n,cq,m,cv,m,vv,12*n,&d)==0);for(size_t i=0;i<n;i++)for(size_t r=0;r<12;r++)NEAR(vv[12*i+r],r==3||r==9?.125*i:0.);}
 for(size_t i=0;i<255*32;i++)D[i]=.25;
 CK(vmar_cin_tangents(cb,256,ca,768,ch,256,cq,255,255,p,D,255*32,32,dt,480,&d)==0);for(size_t r=0;r<15;r++)for(size_t c0=0;c0<32;c0++)NEAR(dt[r*32+c0],r==0||r==6||r==12?63.75:0.);
 CK(vmar_cin_jacobians(cb,17,ca,51,ch,17,cq,16,16,p,cj,240,&d)==0);NEAR(cj[15],1);
 CK(vmar_cin_jacobians(cb,1,ca,3,ch,1,NULL,0,0,p,NULL,0,&d)==0);
 CK(vmar_cin_tangents(cb,1,ca,3,ch,1,NULL,0,0,p,NULL,0,2,dt,30,&d)==0);for(int i=0;i<30;i++)CK(dt[i]==0.);
 CK(vmar_cin_velocities(cb,1,ca,3,ch,1,NULL,0,NULL,0,vv,12,&d)==0);for(int i=0;i<12;i++)CK(vv[i]==0.);
 /* Rejections preserve all numerical outputs and report explicit status. */
 double save[45];memcpy(save,j,sizeof j);q[0]=NAN;
 CK(vmar_cin_jacobians(b,4,a,12,h,4,q,3,0,p,j,45,&d)==VMAR_CIN_NONFINITE);CK(memcmp(save,j,sizeof j)==0);q[0]=.2;
 CK(vmar_cin_jacobians(b,4,a,12,h,4,q,3,0,p,j,44,&d)==VMAR_CIN_CAPACITY);CK(memcmp(save,j,sizeof j)==0);
 CK(vmar_cin_jacobians(b,4,a,12,h,4,q,3,4,p,j,45,&d)==VMAR_CIN_ARGUMENT);CK(memcmp(save,j,sizeof j)==0);
 p[0]=NAN;CK(vmar_cin_jacobians(b,4,a,12,h,4,q,3,0,p,j,45,&d)==VMAR_CIN_NONFINITE);CK(memcmp(save,j,sizeof j)==0);p[0]=1;
 v[0]=NAN;CK(vmar_cin_tangents(b,4,a,12,h,4,q,3,0,p,v,3,1,j,45,&d)==VMAR_CIN_NONFINITE);CK(memcmp(save,j,sizeof j)==0);CK(vmar_cin_velocities(b,4,a,12,h,4,q,3,v,3,j,45,&d)==VMAR_CIN_CAPACITY);v[0]=.1;
 CK(vmar_cin_tangents(b,4,a,12,h,4,q,3,0,p,v,3,33,j,45,&d)==VMAR_CIN_CAPACITY);CK(memcmp(save,j,sizeof j)==0);
 CK(vmar_cin_tangents(b,4,a,12,h,4,q,3,0,p,v,2,1,j,45,&d)==VMAR_CIN_ARGUMENT);CK(memcmp(save,j,sizeof j)==0);
 double savev[48];memcpy(savev,vel,sizeof vel);v[0]=NAN;CK(vmar_cin_velocities(b,4,a,12,h,4,q,3,v,3,vel,48,&d)==VMAR_CIN_NONFINITE);CK(memcmp(savev,vel,sizeof vel)==0);v[0]=.1;
 int f[]={1},par[]={-1},kind[]={0},bad=-2,g=-2;double hh[]={1,0,0,0,1,0,0,0,1,0,0,0,1,1};
 CK(vmar_cin_diff_flat(2,1,f,par,kind,ca,3,hh,14,NULL,0,0,p,3,NULL,0,2,dt,30,&bad,&g)==0);for(int i=0;i<30;i++)CK(dt[i]==0.);
 hh[13]=1.5;CK(vmar_cin_diff_flat(2,1,f,par,kind,ca,3,hh,14,NULL,0,0,p,3,NULL,0,2,dt,30,&bad,&g)==VMAR_CIN_ARGUMENT);
 printf("MP-F4-C differential: %d checks PASS\n",checks);return 0;
}
