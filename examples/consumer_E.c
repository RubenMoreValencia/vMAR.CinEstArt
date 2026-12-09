#include <vmar_cinestart/cinestart.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
int main(void){
 vmar_cin_body b[3]={{1,SIZE_MAX,0},{2,0,1},{3,1,1}};vmar_geo_se3 h[3];
 for(int i=0;i<3;i++)h[i]=(vmar_geo_se3){.rotation={{1,0,0,0,1,0,0,0,1}},.translation={i==2?1.5:0,0,0},.to_frame=i?(uint32_t)i:1,.from_frame=(uint32_t)i+1};
 double a[9]={0,0,0,0,0,1,0,0,1},q[2]={0,0},p[3]={1,0,0},goal[3]={2,0,0},lo[2]={-3,-3},hi[2]={3,3},ts[2]={1,1},qs[2]={1,1},post[2]={0,0},cfg[14]={2,150,20,2,1e-12,1e-10,1e-3,.001,.1,1e-9,1e-13,.5,0,.3};
 size_t cap=vmar_cin_inverse_size(2,2,150);double *o=malloc(cap*sizeof(double));if(!o)return 1;vmar_cin_fk_detail d;int na;
 int s=vmar_cin_ik(b,3,a,9,h,3,2,3,p,goal,NULL,q,2,lo,hi,ts,2,qs,post,cfg,o,cap,&d,&na);
 if(s||o[0]!=0||o[4]>1e-9||o[10]<1){fprintf(stderr,"IK s=%d geo=%d na=%d\n",s,d.geo,na);free(o);return 2;}
 printf("MP-F4-E installed consumer PASS: residual=%.12g iterations=%.0f escapes=%.0f\n",o[4],o[1],o[10]);free(o);return 0;
}
