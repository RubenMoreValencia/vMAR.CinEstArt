#include <vmar_cinestart/cinestart.h>
#include <math.h>
#include <stdio.h>
int main(void){
 vmar_cin_body b[3]={{1,SIZE_MAX,0},{2,0,1},{3,1,1}};vmar_geo_se3 h[3];
 for(int i=0;i<3;i++)h[i]=(vmar_geo_se3){.rotation={{1,0,0,0,1,0,0,0,1}},.translation={i==2?1.5:0,0,0},.to_frame=i?(uint32_t)i:1,.from_frame=(uint32_t)i+1};
 double a[9]={0,0,0,0,0,1,0,0,1},q[2]={.4,.5},p[3]={1,0,0},j[30],o[41],scale[2]={1,1},z[2]={1,0},y[2]={1,1};vmar_cin_fk_detail d;int ns;
 for(int singular=0;singular<2;singular++){
  if(singular)q[1]=0;
  if(vmar_cin_jacobians(b,3,a,9,h,3,q,2,2,p,j,30,&d))return 1;
  if(vmar_cin_diagnostic(2,2,j,4,scale,2,scale,2,2,1e-12,1e-10,.001,.03,z,2,y,2,o,41,&ns))return 2;
  if(o[0]!=(singular?1:2)||o[4]!=(singular?2:0))return 3;
  if(!singular&&fabs(exp(o[10])-1.5*fabs(sin(q[1])))>1e-10)return 4;
  printf("C-D 2R: q2=%.6g rank=%.0f class=%.0f sigma_max=%.12g\n",q[1],o[0],o[4],o[6]);
 }
 puts("MP-F4-D installed consumer PASS");return 0;
}
