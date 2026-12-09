#include <vmar_cinestart/core.h>
#include <math.h>
#include <stdio.h>
static int checks;
#define CK(x) do{++checks;if(!(x)){fprintf(stderr,"FAIL %d\n",__LINE__);return 1;}}while(0)
int main(void){
 vmar_cin_body b[]={{4,2,VMAR_CIN_REVOLUTE},{1,SIZE_MAX,VMAR_CIN_FIXED},{3,1,VMAR_CIN_PRISMATIC},{7,1,VMAR_CIN_FIXED}};
 size_t o[4],f[4];vmar_cin_dimensions d;
 CK(vmar_cin_topology(b,4,o,f,4,&d)==0);CK(d.root==1&&d.nq==2&&d.nv==2);CK(o[0]==1&&o[1]==2&&o[2]==3&&o[3]==0);CK(f[0]==0&&f[1]==SIZE_MAX&&f[2]==1&&f[3]==SIZE_MAX);
 b[2].parent=0;CK(vmar_cin_topology(b,4,o,f,4,&d)==VMAR_CIN_TOPOLOGY);CK(o[0]==1&&d.nq==2);b[2].parent=1;
 b[3].frame=3;CK(vmar_cin_topology(b,4,o,f,4,&d)==VMAR_CIN_TOPOLOGY);b[3].frame=7;
 CK(vmar_cin_topology(b,4,o,f,3,&d)==VMAR_CIN_CAPACITY);b[3].parent=99;CK(vmar_cin_topology(b,4,o,f,4,&d)==VMAR_CIN_TOPOLOGY);
 double a[3]={0,0,1},t[6];for(int i=-20;i<=20;i++){double q=i*.125;CK(vmar_cin_joint_twist(VMAR_CIN_REVOLUTE,a,q,t)==0);CK(t[2]==q&&t[0]==0&&t[1]==0&&t[3]==0&&t[4]==0&&t[5]==0);CK(vmar_cin_joint_twist(VMAR_CIN_PRISMATIC,a,q,t)==0);CK(t[5]==q&&t[0]==0&&t[1]==0&&t[2]==0&&t[3]==0&&t[4]==0);}
 double zero[3]={0},bad[3]={0,0,2};CK(vmar_cin_joint_twist(VMAR_CIN_FIXED,zero,0,t)==0);CK(t[5]==0);t[0]=99;CK(vmar_cin_joint_twist(VMAR_CIN_REVOLUTE,bad,1,t)==VMAR_CIN_AXIS);CK(t[0]==99);CK(vmar_cin_joint_twist(VMAR_CIN_REVOLUTE,a,NAN,t)==VMAR_CIN_NONFINITE);CK(t[0]==99);
 vmar_cin_body longb[256];size_t lo[256],lf[256];for(size_t i=0;i<256;i++)longb[i]=(vmar_cin_body){(uint32_t)(i+1),i?i-1:SIZE_MAX,i?VMAR_CIN_REVOLUTE:VMAR_CIN_FIXED};CK(vmar_cin_topology(longb,256,lo,lf,256,&d)==0);CK(d.nq==255&&lo[255]==255&&lf[255]==254);
 printf("MP-F4-A core: %d checks PASS\n",checks);return 0;
}
