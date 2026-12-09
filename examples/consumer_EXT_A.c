/* Scalar F5-S preflight, not a dynamics library. One-body pendulum torque
 * via existing spatial inertia, momentum and force operators. */
#include <vmar_cinestart/cinestart.h>
#include <vmar_geoalgspa/spatial.h>
#include <math.h>
#include <stdio.h>
int main(void){
 vmar_cin_body b[2]={{1,SIZE_MAX,VMAR_CIN_FIXED},{2,0,VMAR_CIN_REVOLUTE}};
 vmar_geo_se3 h[2]={{.rotation={{1,0,0,0,1,0,0,0,1}},.translation={0,0,0},.to_frame=1,.from_frame=1},{.rotation={{1,0,0,0,1,0,0,0,1}},.translation={0,0,0},.to_frame=1,.from_frame=2}};
 double axes[6]={0,0,0,0,0,1},q[1]={.4},v[1]={.7},a[1]={.3};vmar_cin_motion2_state z[2];vmar_cin_second_detail d;
 if(vmar_cin_motion2(b,2,axes,6,h,2,q,1,v,1,a,1,z,2,&d))return 1;
 const double mass=2.,ell=.8,g=9.81,izz=.2;
 double center[3]={0,-ell,0},Ic[9]={.15,0,0,0,.15,0,0,0,izz},I[36],gW[6]={0,0,0,0,-g,0},gb[6],A[6],momentum[6],force[6],cross[6],S[6],tau;vmar_geo_se3 inv;
 if(vmar_geo_spatial_inertia(mass,center,Ic,I)||vmar_geo_se3_inverse(&z[1].pose,&inv)||vmar_geo_spatial_motion(&inv,gW,gb))return 2;
 for(int i=0;i<6;i++)A[i]=z[1].acceleration[i]-gb[i];
 if(vmar_geo_spatial_momentum(I,z[1].velocity,momentum)||vmar_geo_spatial_momentum(I,A,force)||vmar_geo_spatial_cross_force(z[1].velocity,momentum,cross))return 3;
 for(int i=0;i<6;i++)force[i]+=cross[i];
 if(vmar_cin_joint_twist(b[1].kind,axes+3,1.,S)||vmar_geo_spatial_power(S,force,&tau))return 4;
 double expected=(izz+mass*ell*ell)*a[0]+mass*g*ell*sin(q[0]);
 if(!isfinite(tau)||fabs(tau-expected)>1e-10*fmax(1.,fabs(expected)))return 5;
 printf("MP-F4-EXT-A installed F5-S preflight PASS: torque=%.12g reference=%.12g\n",tau,expected);return 0;
}
