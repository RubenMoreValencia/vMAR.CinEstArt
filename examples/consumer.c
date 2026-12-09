#include <vmar_cinestart/cinestart.h>
#include <stdio.h>
#include <math.h>
int main(void){
 vmar_cin_body b[3]={{1,SIZE_MAX,0},{2,0,1},{3,1,1}};
 vmar_geo_se3 h[3],out[3];
 for(int i=0;i<3;i++)h[i]=(vmar_geo_se3){.rotation={{1,0,0,0,1,0,0,0,1}},.translation={i==2?1.5:0,0,0},.to_frame=i?(uint32_t)i:1,.from_frame=(uint32_t)i+1};
 double a[9]={0,0,0,0,0,1,0,0,1},q[2]={.4,.5},p[3]={1,0,0},y[3];vmar_cin_fk_detail d;int g=0;
 if(vmar_cin_fk(b,3,a,9,h,3,q,2,out,3,&d))return 1;
 if(vmar_cin_point(out+2,p,y,&g))return 2;
 if(fabs(y[0]-(1.5*cos(.4)+cos(.9)))>1e-12||fabs(y[1]-(1.5*sin(.4)+sin(.9)))>1e-12)return 3;
 printf("MP-F4-B installed consumer PASS: x=%.15g y=%.15g\n",y[0],y[1]);return 0;
}
