#include <vmar_cinestart/cinestart.h>
#include <string.h>
vmar_cin_status vmar_cin_joint_pose(vmar_cin_kind kind,const double axis[3],double q,const vmar_geo_se3 *home,vmar_geo_se3 *out,int *detail){
 if(!home||!out||!detail||!home->to_frame||!home->from_frame||home->to_frame==home->from_frame)return VMAR_CIN_ARGUMENT;
 double xi[6];vmar_cin_status s=vmar_cin_joint_twist(kind,axis,q,xi);if(s)return s;
 vmar_geo_se3 delta,result;
 vmar_geo_status g=vmar_geo_se3_exp(xi,home->from_frame,home->from_frame,&delta);
 if(g==VMAR_GEO_OK)g=vmar_geo_se3_compose(home,&delta,&result);
 *detail=(int)g;if(g!=VMAR_GEO_OK)return VMAR_CIN_GEO;*out=result;return VMAR_CIN_OK;
}
void vmar_cin_pose_bridge(int *kind,double *axis,double *q,double *home,int *frames,double *out,int *status,int *detail){
 if(frames[0]<=0||frames[1]<=0){*status=VMAR_CIN_ARGUMENT;return;}
 vmar_geo_se3 h,r;memcpy(h.rotation.data,home,9*sizeof(double));memcpy(h.translation,home+9,3*sizeof(double));h.to_frame=(uint32_t)frames[0];h.from_frame=(uint32_t)frames[1];
 *status=vmar_cin_joint_pose((vmar_cin_kind)*kind,axis,*q,&h,&r,detail);if(*status==0){memcpy(out,r.rotation.data,9*sizeof(double));memcpy(out+9,r.translation,3*sizeof(double));}
}
