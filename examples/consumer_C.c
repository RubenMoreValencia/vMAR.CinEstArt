#include <vmar_cinestart/cinestart.h>
#include <stdio.h>
#include <math.h>
int main(void){
 vmar_cin_body b[3]={{1,SIZE_MAX,0},{2,0,1},{3,1,1}};vmar_geo_se3 h[3];
 for(int i=0;i<3;i++)h[i]=(vmar_geo_se3){.rotation={{1,0,0,0,1,0,0,0,1}},.translation={i==2?1.5:0,0,0},.to_frame=i?(uint32_t)i:1,.from_frame=(uint32_t)i+1};
 double a[9]={0,0,0,0,0,1,0,0,1},q[2]={.4,.5},p[3]={1,0,0},v[2]={.5,-.3},j[30],dy[15];vmar_cin_fk_detail d;
 if(vmar_cin_jacobians(b,3,a,9,h,3,q,2,2,p,j,30,&d)||vmar_cin_tangents(b,3,a,9,h,3,q,2,2,p,v,2,1,dy,15,&d))return 1;
 double dx=-.75*sin(.4)-.2*sin(.9),ddy=.75*cos(.4)+.2*cos(.9);
 if(fabs(dy[0]-dx)>1e-12||fabs(dy[1]-ddy)>1e-12||fabs(dy[2])>1e-12)return 2;
 printf("MP-F4-C installed consumer PASS: vx=%.15g vy=%.15g\n",dy[0],dy[1]);return 0;
}
