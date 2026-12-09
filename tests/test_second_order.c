#include <vmar_cinestart/cinestart.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define M VMAR_CIN_MAX_BODIES
static size_t checks;
#define CHECK(x) do{checks++;if(!(x)){fprintf(stderr,"EXT-A FAIL line %d: %s\n",__LINE__,#x);exit(1);}}while(0)
static void closev(const double *x,const double *y,size_t n){for(size_t i=0;i<n;i++)CHECK(isfinite(x[i])&&fabs(x[i]-y[i])<=2e-10*fmax(1.,fabs(y[i])));}
static vmar_geo_se3 home(uint32_t to,uint32_t from,double x){return (vmar_geo_se3){.rotation={{1,0,0,0,1,0,0,0,1}},.translation={x,0,0},.to_frame=to,.from_frame=from};}
int main(void){
 vmar_cin_body b[3]={{30,2,VMAR_CIN_REVOLUTE},{10,SIZE_MAX,VMAR_CIN_FIXED},{20,1,VMAR_CIN_REVOLUTE}};
 vmar_geo_se3 h[3]={home(20,30,1.5),home(10,10,0),home(10,20,0)};
 double axes[9]={0,0,1,0,0,0,0,0,1},q[2]={0,0},v[2]={2,1},a[2]={-.7,.4},zero[2]={0,0},p[3]={1,0,0};
 vmar_cin_motion2_state z[3],bias[3],sentinel[3];vmar_cin_second_detail d;vmar_cin_fk_detail fd;double out[6],J[30],vel[36];
 CHECK(vmar_cin_motion2(b,3,axes,9,h,3,q,2,v,2,a,2,z,3,&d)==0);
 CHECK(vmar_cin_motion2(b,3,axes,9,h,3,q,2,v,2,zero,2,bias,3,&d)==0);
 CHECK(vmar_cin_velocities(b,3,axes,9,h,3,q,2,v,2,vel,36,&fd)==0);
 CHECK(vmar_cin_point_acceleration(&z[0].pose,z[0].velocity,z[0].acceleration,p,out,&d)==0);
 closev(out,(double[]){0,4.5,0,-10.5,.3,0},6);
 CHECK(vmar_cin_point_acceleration(&z[0].pose,z[0].velocity,z[0].bias,p,out,&d)==0);
 closev(out,(double[]){0,4.5,0,-10.5,0,0},6);
 for(size_t i=0;i<3;i++){
  closev(z[i].velocity,vel+12*i,6);closev(z[i].bias,bias[i].acceleration,6);
  CHECK(vmar_cin_jacobians(b,3,axes,9,h,3,q,2,i,p,J,30,&fd)==0);
  for(size_t j=0;j<6;j++){double x=z[i].acceleration[j]-z[i].bias[j],y=J[2*(j+3)]*a[0]+J[2*(j+3)+1]*a[1];closev(&x,&y,1);}
 }
 memset(sentinel,0x5a,sizeof sentinel);memcpy(z,sentinel,sizeof z);
 CHECK(vmar_cin_motion2(b,3,axes,9,h,3,q,2,v,1,a,2,z,3,&d)==VMAR_CIN_ARGUMENT);CHECK(memcmp(z,sentinel,sizeof z)==0);
 CHECK(vmar_cin_motion2(b,3,axes,9,h,3,q,2,v,2,a,2,z,2,&d)==VMAR_CIN_CAPACITY);CHECK(memcmp(z,sentinel,sizeof z)==0);
 v[0]=NAN;CHECK(vmar_cin_motion2(b,3,axes,9,h,3,q,2,v,2,a,2,z,3,&d)==VMAR_CIN_NONFINITE);CHECK(memcmp(z,sentinel,sizeof z)==0);v[0]=2;
 b[0].parent=0;CHECK(vmar_cin_motion2(b,3,axes,9,h,3,q,2,v,2,a,2,z,3,&d)!=0);CHECK(memcmp(z,sentinel,sizeof z)==0);b[0].parent=2;
 double badp[3]={0,NAN,0};for(size_t j=0;j<6;j++)out[j]=777;
 CHECK(vmar_cin_point_acceleration(h,(double[6]){0},(double[6]){0},badp,out,&d)==VMAR_CIN_NONFINITE);
 for(size_t j=0;j<6;j++)CHECK(out[j]==777);
 vmar_cin_body root={10,SIZE_MAX,0};vmar_geo_se3 hr=home(999,10,2);double rootaxis[3]={0};vmar_cin_motion2_state zr;
 CHECK(vmar_cin_motion2(&root,1,rootaxis,3,&hr,1,NULL,0,NULL,0,NULL,0,&zr,1,&d)==0);
 closev(zr.velocity,(double[6]){0},6);closev(zr.acceleration,(double[6]){0},6);closev(zr.bias,(double[6]){0},6);CHECK(zr.pose.to_frame==999&&zr.pose.from_frame==10);
 static vmar_cin_body big[M];static vmar_geo_se3 hb[M];static double ax[3*M],qb[M-1],vb[M-1],ab[M-1];static vmar_cin_motion2_state zb[M];
 for(size_t i=0;i<M;i++){big[i]=(vmar_cin_body){(uint32_t)i+1,i?i-1:SIZE_MAX,i?VMAR_CIN_PRISMATIC:VMAR_CIN_FIXED};hb[i]=home(i?(uint32_t)i:1,(uint32_t)i+1,0);if(i){ax[3*i]=1;qb[i-1]=.1;vb[i-1]=.25;ab[i-1]=-.125;}}
 CHECK(vmar_cin_motion2(big,M,ax,3*M,hb,M,qb,M-1,vb,M-1,ab,M-1,zb,M,&d)==0);
 for(size_t i=0;i<M;i++){closev(zb[i].velocity,(double[]){0,0,0,.25*i,0,0},6);closev(zb[i].acceleration,(double[]){0,0,0,-.125*i,0,0},6);closev(zb[i].bias,(double[6]){0},6);}
 printf("MP-F4-EXT-A second order: %zu checks PASS\n",checks);return 0;
}
