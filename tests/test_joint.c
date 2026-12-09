#include <vmar_cinestart/cinestart.h>
#include <math.h>
#include <stdio.h>
static int count;
#define CK(x) do{++count;if(!(x)){fprintf(stderr,"FAIL line %d\n",__LINE__);return 1;}}while(0)
int main(void){vmar_geo_se3 h={.rotation={{0,-1,0,1,0,0,0,0,1}},.translation={1,2,3},.to_frame=1,.from_frame=2},r;double a[3]={1,0,0};int d=0;
 for(int i=-20;i<=20;i++){double q=i*.1,c=cos(q),s=sin(q);double expected[9]={0,-c,s,1,0,0,0,s,c};CK(vmar_cin_joint_pose(VMAR_CIN_REVOLUTE,a,q,&h,&r,&d)==0);for(int j=0;j<9;j++)CK(fabs(r.rotation.data[j]-expected[j])<1e-12);CK(r.to_frame==1&&r.from_frame==2&&r.translation[0]==1&&r.translation[1]==2&&r.translation[2]==3);CK(vmar_cin_joint_pose(VMAR_CIN_PRISMATIC,a,q,&h,&r,&d)==0);CK(fabs(r.translation[1]-2-q)<1e-12&&r.translation[0]==1&&r.translation[2]==3);}
 r.translation[0]=77;h.rotation.data[0]=4;CK(vmar_cin_joint_pose(VMAR_CIN_REVOLUTE,a,0,&h,&r,&d)==VMAR_CIN_GEO);CK(r.translation[0]==77&&d!=0);puts("MP-F4-A joint oracle PASS");printf("%d checks\n",count);return 0;}
