#include <vmar_cinestart/cinestart.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
static int checks;
#define CK(x) do{++checks;if(!(x)){fprintf(stderr,"FK failure line %d: %s\n",__LINE__,#x);return 1;}}while(0)
#define NEAR(a,b) CK(fabs((a)-(b))<=2e-11)
static vmar_geo_se3 pose(uint32_t to,uint32_t from,double x,double y,double z){return(vmar_geo_se3){.rotation={{1,0,0,0,1,0,0,0,1}},.translation={x,y,z},.to_frame=to,.from_frame=from};}
int main(void){
 /* Input order deliberately shuffled; q order by input index, not traversal. */
 vmar_cin_body b[4]={{30,2,VMAR_CIN_REVOLUTE},{40,3,VMAR_CIN_PRISMATIC},{20,3,VMAR_CIN_REVOLUTE},{10,SIZE_MAX,VMAR_CIN_FIXED}};
 vmar_geo_se3 h[4]={pose(20,30,1.5,0,0),pose(10,40,0,2,0),pose(10,20,0,0,0),pose(10,10,0,0,0)},out[4],saved[4];
 double a[12]={0,0,1,1,0,0,0,0,1,0,0,0};vmar_cin_fk_detail d;
 for(int k=-15;k<=15;k++)for(int j=-15;j<=15;j++){
  double q[3]={k*.1,.25,j*.1},x=q[2],y=q[0],p[3]={1,0,0},point[3];int g=0;
  CK(vmar_cin_fk(b,4,a,12,h,4,q,3,out,4,&d)==VMAR_CIN_OK);
  CK(out[0].to_frame==10&&out[0].from_frame==30);CK(out[1].from_frame==40);
  NEAR(out[0].translation[0],1.5*cos(x));NEAR(out[0].translation[1],1.5*sin(x));
  NEAR(out[0].rotation.data[0],cos(x+y));NEAR(out[0].rotation.data[3],sin(x+y));
  NEAR(out[1].translation[0],.25);NEAR(out[1].translation[1],2);
  CK(vmar_cin_point(out,p,point,&g)==VMAR_CIN_OK);NEAR(point[0],1.5*cos(x)+cos(x+y));NEAR(point[1],1.5*sin(x)+sin(x+y));NEAR(point[2],0);
  vmar_geo_se3 rel;CK(vmar_cin_relative(out+2,out,&rel,&g)==VMAR_CIN_OK);CK(rel.to_frame==20&&rel.from_frame==30);NEAR(rel.translation[0],1.5);NEAR(rel.translation[1],0);NEAR(rel.rotation.data[0],cos(y));
 }
 memcpy(saved,out,sizeof saved);double q[3]={.2,.3,.4};
 CK(vmar_cin_fk(b,4,a,12,h,4,q,2,out,4,&d)==VMAR_CIN_ARGUMENT);CK(!memcmp(saved,out,sizeof saved));
 CK(vmar_cin_fk(b,4,a,12,h,4,q,3,out,3,&d)==VMAR_CIN_CAPACITY);CK(!memcmp(saved,out,sizeof saved));
 h[0].to_frame=99;CK(vmar_cin_fk(b,4,a,12,h,4,q,3,out,4,&d)==VMAR_CIN_TOPOLOGY&&d.body==0);CK(!memcmp(saved,out,sizeof saved));h[0].to_frame=20;
 a[5]=2;CK(vmar_cin_fk(b,4,a,12,h,4,q,3,out,4,&d)==VMAR_CIN_AXIS&&d.body==1);CK(!memcmp(saved,out,sizeof saved));a[5]=0;
 q[0]=NAN;CK(vmar_cin_fk(b,4,a,12,h,4,q,3,out,4,&d)==VMAR_CIN_NONFINITE&&d.body==0);CK(!memcmp(saved,out,sizeof saved));q[0]=.2;
 h[3].translation[0]=1;CK(vmar_cin_fk(b,4,a,12,h,4,q,3,out,4,&d)==VMAR_CIN_TOPOLOGY);CK(!memcmp(saved,out,sizeof saved));
 h[3]=pose(999,10,1,2,3);h[3].rotation.data[0]=0;h[3].rotation.data[1]=-1;h[3].rotation.data[3]=1;h[3].rotation.data[4]=0;
 CK(vmar_cin_fk(b,4,a,12,h,4,q,3,out,4,&d)==VMAR_CIN_OK);NEAR(out[1].translation[0],-1);NEAR(out[1].translation[1],2.3);NEAR(out[1].translation[2],3);CK(out[0].to_frame==999);
 memcpy(saved,out,sizeof saved);
 h[3].to_frame=30;CK(vmar_cin_fk(b,4,a,12,h,4,q,3,out,4,&d)==VMAR_CIN_TOPOLOGY);CK(!memcmp(saved,out,sizeof saved));h[3].to_frame=999;
 h[0].rotation.data[0]=2;CK(vmar_cin_fk(b,4,a,12,h,4,q,3,out,4,&d)==VMAR_CIN_GEO&&d.body==0&&d.geo!=0);CK(!memcmp(saved,out,sizeof saved));h[0].rotation.data[0]=1;
 int rg=0;vmar_geo_se3 rp=pose(77,78,0,0,0),rp0,other=out[1];memcpy(&rp0,&rp,sizeof rp);other.to_frame=888;
 CK(vmar_cin_relative(out,&other,&rp,&rg)==VMAR_CIN_GEO&&rg!=0);CK(!memcmp(&rp,&rp0,sizeof rp));
 /* Nonparallel rotations Rx then Ry then Rz, analytic result applied to x. */
 vmar_cin_body s[4]={{1,SIZE_MAX,0},{2,0,1},{3,1,1},{4,2,1}};
 vmar_geo_se3 sh[4]={pose(1,1,0,0,0),pose(1,2,0,0,0),pose(2,3,0,0,0),pose(3,4,0,0,0)};
 double sa[12]={0,0,0,1,0,0,0,1,0,0,0,1},sq[3]={.3,.4,.5};
 CK(vmar_cin_fk(s,4,sa,12,sh,4,sq,3,out,4,&d)==0);
 NEAR(out[3].rotation.data[0],cos(.4)*cos(.5));NEAR(out[3].rotation.data[3],cos(.3)*sin(.5)+sin(.3)*sin(.4)*cos(.5));NEAR(out[3].rotation.data[6],sin(.3)*sin(.5)-cos(.3)*sin(.4)*cos(.5));
 /* Long chain and zero-DOF root-only; no truncation at 16. */
 vmar_cin_body cb[256];vmar_geo_se3 ch[256],co[256];double ca[768]={0},cq[255];
 for(int i=0;i<256;i++){cb[i]=(vmar_cin_body){(uint32_t)i+1,i? (size_t)i-1:SIZE_MAX,i?VMAR_CIN_PRISMATIC:VMAR_CIN_FIXED};ch[i]=pose(i?(uint32_t)i:1,(uint32_t)i+1,i?.02:0,0,0);if(i){ca[3*i]=1;cq[i-1]=.01;}}
 CK(vmar_cin_fk(cb,1,ca,3,ch,1,NULL,0,co,1,&d)==0);CK(co[0].from_frame==1);
 for(size_t n=16;n<=256;n*=2){CK(vmar_cin_fk(cb,n,ca,3*n,ch,n,cq,n-1,co,n,&d)==0);for(size_t i=0;i<n;i++){NEAR(co[i].translation[0],.03*i);CK(co[i].from_frame==i+1&&co[i].to_frame==1);}}
 CK(vmar_cin_fk(cb,17,ca,51,ch,17,cq,16,co,17,&d)==0);NEAR(co[16].translation[0],.48);
 /* FFI dimensions, frame metadata, output sentinel. */
 int f[]={1},pa[]={-1},ki[]={0},bad=-2,g=-2;double flat[]={1,0,0,0,1,0,0,0,1,0,0,0,1,1},fo[15];for(int i=0;i<15;i++)fo[i]=42;
 CK(vmar_cin_fk_flat(1,f,pa,ki,ca,3,flat,14,NULL,0,fo,15,&bad,&g)==0);CK(fo[12]==1&&fo[13]==1&&fo[14]==42);
 double snap[15];memcpy(snap,fo,sizeof fo);flat[13]=1.5;CK(vmar_cin_fk_flat(1,f,pa,ki,ca,3,flat,14,NULL,0,fo,15,&bad,&g)==VMAR_CIN_ARGUMENT);CK(!memcmp(snap,fo,sizeof fo));
 printf("MP-F4-B FK: %d checks PASS\n",checks);return 0;
}
