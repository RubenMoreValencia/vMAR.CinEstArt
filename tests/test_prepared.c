#include <vmar_cinestart/cinestart.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#define CK(x) do{if(!(x)){fprintf(stderr,"line %d: %s\n",__LINE__,#x);return 1;}}while(0)
#define NEAR(a,b,t) (fabs((a)-(b))<=(t)*fmax(1.,fmax(fabs(a),fabs(b))))
int main(void){
 vmar_cin_body b[3]={{1,SIZE_MAX,VMAR_CIN_FIXED},{2,0,VMAR_CIN_REVOLUTE},{3,1,VMAR_CIN_REVOLUTE}};
 double ax[9]={0,0,0,0,0,1,0,0,1};
 vmar_geo_se3 h[3]={
  {.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=1,.from_frame=1},
  {.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=1,.from_frame=2},
  {.rotation={{1,0,0,0,1,0,0,0,1}},.translation={1.5,0,0},.to_frame=2,.from_frame=3}};
 double q[2]={.2,-.3},v[2]={1.,2.},a[2]={.4,-.7};
 vmar_cin_prepared_model *m=NULL;vmar_cin_prepared_detail pd;
 CK(vmar_cin_prepared_abi()==VMAR_CIN_PREPARED_ABI);
 CK(vmar_cin_prepared_create(b,3,ax,9,h,3,&m,&pd)==VMAR_CIN_OK&&m);
 size_t n=0;vmar_cin_dimensions dim;
 CK(vmar_cin_prepared_query(m,&n,&dim)==VMAR_CIN_OK&&n==3&&dim.nq==2&&dim.nv==2);
 CK(vmar_cin_prepared_storage_bytes(m)>0);
 vmar_cin_motion2_state x[3],y[3];vmar_cin_second_detail sd;
 CK(vmar_cin_motion2(b,3,ax,9,h,3,q,2,v,2,a,2,x,3,&sd)==VMAR_CIN_OK);
 CK(vmar_cin_motion2_prepared(m,q,2,v,2,a,2,y,3,&pd)==VMAR_CIN_OK);
 CK(memcmp(x,y,sizeof x)==0);
 vmar_cin_task_point tasks[3]={{2,{1,0,0}},{2,{0,1,0}},{1,{.25,0,0}}};
 vmar_cin_task_state out[3];memset(out,0,sizeof out);
 CK(vmar_cin_tasks2_prepared(m,q,2,v,2,a,2,tasks,3,out,3,&pd)==VMAR_CIN_OK);
 for(size_t i=0;i<3;i++){
  double point[3],bias[6];
  CK(vmar_cin_point(&x[tasks[i].body].pose,tasks[i].point,point,&pd.geo)==VMAR_CIN_OK);
  CK(vmar_cin_point_acceleration(&x[tasks[i].body].pose,x[tasks[i].body].velocity,x[tasks[i].body].acceleration,tasks[i].point,bias,&sd)==VMAR_CIN_OK);
  for(size_t j=0;j<3;j++){CK(NEAR(out[i].position[j],point[j],1e-13));CK(NEAR(out[i].velocity[j],bias[j],1e-13));CK(NEAR(out[i].acceleration[j],bias[j+3],1e-13));}
  CK(vmar_cin_point_acceleration(&x[tasks[i].body].pose,x[tasks[i].body].velocity,x[tasks[i].body].bias,tasks[i].point,bias,&sd)==VMAR_CIN_OK);
  for(size_t j=0;j<3;j++)CK(NEAR(out[i].bias[j],bias[j+3],1e-13));
 }
 vmar_cin_task_state sentinel;memset(&sentinel,0x5a,sizeof sentinel);vmar_cin_task_state save=sentinel;
 vmar_cin_task_point bad={3,{0,0,0}};
 CK(vmar_cin_tasks2_prepared(m,q,2,v,2,a,2,&bad,1,&sentinel,1,&pd)==VMAR_CIN_ARGUMENT);
 CK(memcmp(&sentinel,&save,sizeof save)==0);
 vmar_cin_prepared_destroy(m);
 vmar_cin_body root={1,SIZE_MAX,VMAR_CIN_FIXED};double zero_axis[3]={0};vmar_geo_se3 root_home={.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=1,.from_frame=1};
 CK(vmar_cin_prepared_create(&root,1,zero_axis,3,&root_home,1,&m,&pd)==VMAR_CIN_OK);
 CK(vmar_cin_motion2_prepared(m,NULL,0,NULL,0,NULL,0,y,1,&pd)==VMAR_CIN_OK);
 vmar_cin_prepared_destroy(m);
 puts("prepared CIN-H02 PASS");return 0;
}
