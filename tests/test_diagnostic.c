#include <vmar_cinestart/diagnostic.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
static unsigned checks;
#define CK(x) do{checks++;if(!(x)){fprintf(stderr,"D fail line %d: %s\n",__LINE__,#x);return 1;}}while(0)
int main(void){
 double j[4]={2,0,0,0.5},ts[2]={1,1},qs[2]={1,1},z[2]={3,4},y[2]={5,6},out[64];int ns;
 size_t len=vmar_cin_diagnostic_size(2,2);CK(len==41);
 CK(!vmar_cin_diagnostic(2,2,j,4,ts,2,qs,2,2,1e-12,1e-10,.01,.1,z,2,y,2,out,len,&ns));CK(ns==0);CK(out[0]==2&&out[4]==0);CK(fabs(out[9]-4)<1e-13);CK(fabs(out[10])<1e-13);CK(fabs(out[15]-2)<1e-13);CK(fabs(out[16]-.5)<1e-13);CK(fabs(out[25]-.5)<1e-13);CK(fabs(out[28]-2)<1e-13);CK(fabs(out[29]-2/4.01)<1e-13);CK(fabs(out[32]-.5/.26)<1e-13);CK(fabs(out[37])<1e-13&&fabs(out[38])<1e-13);CK(fabs(out[39]-5)<1e-13&&fabs(out[40]-6)<1e-13);
 j[3]=0;CK(!vmar_cin_diagnostic(2,2,j,4,ts,2,qs,2,2,1e-12,1e-10,.01,.1,z,2,y,2,out,len,&ns));CK(out[0]==1&&out[4]==2&&isinf(out[9])&&out[10]==-INFINITY);CK(fabs(out[37])<1e-13&&fabs(out[38]-4)<1e-13);CK(fabs(out[39]-5)<1e-13&&fabs(out[40])<1e-13);
 j[3]=.001;CK(!vmar_cin_diagnostic(2,2,j,4,ts,2,qs,2,2,1e-12,1e-10,.01,.1,z,2,y,2,out,len,&ns));CK(out[4]==1);
 j[3]=.5;CK(!vmar_cin_diagnostic(2,2,j,4,ts,2,qs,2,1,1e-12,1e-10,.01,.1,z,2,y,2,out,len,&ns));CK(out[4]==3);
 for(size_t i=0;i<len;i++){out[i]=123;}
 CK(vmar_cin_diagnostic(2,2,j,4,ts,2,qs,2,2,1e-12,1e-10,.01,.1,z,2,y,2,out,len-1,&ns)==VMAR_CIN_CAPACITY);for(size_t i=0;i<len;i++){CK(out[i]==123);}
 ts[0]=0;CK(vmar_cin_diagnostic(2,2,j,4,ts,2,qs,2,2,1e-12,1e-10,.01,.1,z,2,y,2,out,len,&ns)==VMAR_CIN_ARGUMENT);ts[0]=1;
 CK(!vmar_cin_diagnostic(2,0,NULL,0,ts,2,NULL,0,0,1e-12,1e-10,.01,.1,NULL,0,y,2,out,len,&ns));CK(out[0]==0&&out[2]==2&&out[4]==0&&out[10]==-INFINITY);CK(out[15]==0&&out[20]==0);
 /* Wide rectangular, inactive columns and fixed normalized task. */
 double w[510]={0},q[255],v[255];for(size_t i=0;i<255;i++){q[i]=1;v[i]=1;}w[0]=2;w[256]=1;
 size_t size=vmar_cin_diagnostic_size(2,255);double *o=malloc(size*sizeof(double));CK(o!=NULL);CK(!vmar_cin_diagnostic(2,255,w,510,ts,2,q,255,2,1e-12,1e-10,.01,.1,v,255,y,2,o,size,&ns));CK(o[0]==2&&o[3]==253);size_t start=size-255-2;CK(fabs(o[start])<1e-13&&fabs(o[start+1])<1e-13);for(size_t i=2;i<255;i++){CK(fabs(o[start+i]-1)<1e-13);}free(o);
 printf("MP-F4-D diagnostic: %u checks PASS\n",checks);return 0;
}
