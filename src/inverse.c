#include <vmar_cinestart/inverse.h>
#include <vmar_cinestart/diagnostic.h>
#include <vmar_numalg/matrix.h>
#include <vmar_numalg/vector.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#define N 255u
static int finitev(const double *a,size_t n){for(size_t i=0;i<n;i++)if(!isfinite(a[i]))return 0;return 1;}
static int integer(double x,double a,double b){return isfinite(x)&&x>=a&&x<=b&&x==trunc(x);}
size_t vmar_cin_inverse_size(size_t m,size_t n,size_t it){return m>=1&&m<=6&&n<=N&&it>=1&&it<=1000?VMAR_CIN_E_META+n+m+(it+1)*VMAR_CIN_E_TRACE:0;}
static double clip(double x,double lo,double hi){return fmax(lo,fmin(hi,x));}
static vmar_na_vec vec(const double *p,size_t n){return (vmar_na_vec){p,n,1,n};}
static vmar_na_vec_mut mut(double *p,size_t n){return (vmar_na_vec_mut){p,n,1,n};}
static vmar_cin_status norm(const double *p,size_t n,double *v,int *na){if(!n){*v=0;return VMAR_CIN_OK;}*na=vmar_na_norm_l2(vec(p,n),v);return *na?VMAR_CIN_NUMALG:VMAR_CIN_OK;}
static vmar_cin_status mv(const double *a,size_t m,size_t n,int trans,const double *x,double *y,int *na){double w[N];if(!m||!n){memset(y,0,(trans?n:m)*sizeof(double));return VMAR_CIN_OK;}vmar_na_mat A={a,trans?n:m,trans?m:n,trans?1:n,trans?n:1,m*n};*na=vmar_na_gemv(A,vec(x,trans?m:n),mut(y,trans?n:m),(vmar_na_workspace){w,N});return *na?VMAR_CIN_NUMALG:VMAR_CIN_OK;}
typedef struct {size_t m,n,evals;vmar_cin_residual_fn fn;void *ctx;const double *ts,*qs,*lo,*hi;int *na;} problem;
static vmar_cin_status evaluate(problem *p,const double *q,double *e,double *j,double *y,double *r){vmar_cin_status s=p->fn(p->ctx,q,e,j);p->evals++;if(s)return s;if(!finitev(e,p->m)||(j&&!finitev(j,p->m*p->n)))return VMAR_CIN_NONFINITE;for(size_t i=0;i<p->m;i++)y[i]=p->ts[i]*e[i];if(!finitev(y,p->m))return VMAR_CIN_NONFINITE;return norm(y,p->m,r,p->na);}
/* A strict decrease with a bounded normalized step, followed by projection
 * onto finite box. The acceptance test always evaluates the actual residual. */
static vmar_cin_status trial(problem *p,const double *q,const double *z,double alpha,double radius,double current,double *qt,double *et,double *rr,double *step,int *accepted){double zz[N],y[6],len;vmar_cin_status s=norm(z,p->n,&len,p->na);if(s)return s;*accepted=0;*step=0;if(len==0)return VMAR_CIN_OK;double f=alpha*fmin(1.,radius/len);for(size_t i=0;i<p->n;i++){long double v=(long double)q[i]+(long double)f*p->qs[i]*z[i];qt[i]=clip((double)v,p->lo[i],p->hi[i]);zz[i]=(qt[i]-q[i])/p->qs[i];}if(!finitev(zz,p->n))return VMAR_CIN_NONFINITE;s=norm(zz,p->n,step,p->na);if(s||!*step)return s;s=evaluate(p,qt,et,NULL,y,rr);if(s)return s;*accepted=*rr<current;return VMAR_CIN_OK;}
#define TRY(x) do{s=(x);if(s)goto done;}while(0)
vmar_cin_status vmar_cin_inverse(size_t m,size_t n,vmar_cin_residual_fn eval,void *ctx,const double *q0,const double *lo,const double *hi,const double *ts,const double *qs,const double *posture,const double cfg[14],double *out,size_t oc,int *na){
 if(!na)return VMAR_CIN_ARGUMENT;*na=0;
 if(!eval||!cfg||!out||!ts||m<1||m>6||n>N||(n&&(!q0||!lo||!hi||!qs||!posture)))return VMAR_CIN_ARGUMENT;
 if(!finitev(cfg,14)||!finitev(q0,n)||!finitev(lo,n)||!finitev(hi,n)||!finitev(ts,m)||!finitev(qs,n)||!finitev(posture,n))return VMAR_CIN_NONFINITE;
 if(!integer(cfg[0],0,2)||!integer(cfg[1],1,1000)||!integer(cfg[2],1,30)||!integer(cfg[3],0,(double)(m<n?m:n))||cfg[4]<0||cfg[5]<0||cfg[6]<=0||cfg[6]>1||cfg[7]<=0||cfg[8]<cfg[7]||cfg[9]<=0||cfg[10]<0||cfg[11]<=0||cfg[12]<0||cfg[13]<0)return VMAR_CIN_ARGUMENT;
 for(size_t i=0;i<m;i++)if(ts[i]<=0)return VMAR_CIN_ARGUMENT;
 for(size_t i=0;i<n;i++)if(qs[i]<=0||lo[i]>hi[i]||q0[i]<lo[i]||q0[i]>hi[i])return VMAR_CIN_ARGUMENT;
 size_t maxit=(size_t)cfg[1],bt=(size_t)cfg[2],expected=(size_t)cfg[3],k=m<n?m:n,sz=vmar_cin_inverse_size(m,n,maxit),ds=vmar_cin_diagnostic_size(m,n);if(oc<sz)return VMAR_CIN_CAPACITY;
 double *buf=calloc(sz,sizeof(double)),*d=malloc(ds*sizeof(double));if(!buf||!d){free(buf);free(d);return VMAR_CIN_CAPACITY;}
 double q[N],qt[N],e[6],et[6],j[6*N],y[6],z[N],dir[N],coef[6],tmp[N],A[6*N],r=0,rr=0,step=0,path=0,lambda=cfg[7];size_t it=0,esc=0;int term=2,accepted=0,kind=0;vmar_cin_status s=VMAR_CIN_OK;problem pr={m,n,0,eval,ctx,ts,qs,lo,hi,na};double *trace=buf+12+n+m;
 if(n)memcpy(q,q0,n*sizeof(double));
 for(;;){
  TRY(evaluate(&pr,q,e,j,y,&r));
  if(!it){buf[3]=r;trace[1]=r;trace[7]=(double)pr.evals;}
  for(size_t i=0;i<n;i++){z[i]=cfg[12]*(posture[i]-q[i])/qs[i];if(!isfinite(z[i])){s=VMAR_CIN_NONFINITE;goto done;}}
  lambda=cfg[7];TRY(vmar_cin_diagnostic(m,n,j,m*n,ts,m,qs,n,expected,cfg[4],cfg[5],cfg[6],lambda,z,n,y,m,d,ds,na));
  if(cfg[0]==2){double ratio=expected?d[11]:1.;double t=clip(1.-ratio/cfg[6],0.,1.);double wanted=cfg[7]+(cfg[8]-cfg[7])*t*t;if(wanted!=lambda){lambda=wanted;TRY(vmar_cin_diagnostic(m,n,j,m*n,ts,m,qs,n,expected,cfg[4],cfg[5],cfg[6],lambda,z,n,y,m,d,ds,na));}}
  if(r<=cfg[9]){term=0;break;}if(it==maxit){term=2;break;}if(!n){term=1;break;}
  double *vt=d+15+k+m*k,*pinv=vt+k*n,*damp=pinv+n*m,*pn=damp+n*m+m*m;size_t rank=(size_t)d[0];
  TRY(mv(cfg[0]==0?pinv:damp,n,m,0,y,dir,na));for(size_t i=0;i<n;i++)dir[i]+=pn[i];
  accepted=0;kind=1;for(size_t b=0;b<bt&&!accepted;b++){TRY(trial(&pr,q,dir,ldexp(1.,-(int)b),cfg[11],r,qt,et,&rr,&step,&accepted));if(accepted&&step<=cfg[10])accepted=0;}
  if(!accepted){/* projected gradient fallback; task only */
   for(size_t i=0;i<m;i++)for(size_t h=0;h<n;h++)A[i*n+h]=(double)((long double)ts[i]*j[i*n+h]*qs[h]);
   if(!finitev(A,m*n)){s=VMAR_CIN_NONFINITE;goto done;}TRY(mv(A,m,n,1,y,dir,na));kind=2;
   for(size_t b=0;b<bt&&!accepted;b++){TRY(trial(&pr,q,dir,ldexp(1.,-(int)b),cfg[11],r,qt,et,&rr,&step,&accepted));if(accepted&&step<=cfg[10])accepted=0;}
  }
  if(!accepted&&cfg[13]>0){/* deterministic exploration in retained nullspace;
      also probes coordinates when full rank or projected seed vanishes. */
   kind=3;double radius=fmin(cfg[11],cfg[13]);
   for(size_t h=0;h<n&&!accepted;h++){
    memset(z,0,n*sizeof(double));z[h]=1.;memcpy(dir,z,n*sizeof(double));
    if(rank<n&&rank){TRY(mv(vt,rank,n,0,z,coef,na));TRY(mv(vt,rank,n,1,coef,tmp,na));for(size_t i=0;i<n;i++)dir[i]-=tmp[i];}
    double len;TRY(norm(dir,n,&len,na));if(len<1e-10){memcpy(dir,z,n*sizeof(double));len=1.;}for(size_t i=0;i<n;i++)dir[i]*=radius/len;
    for(size_t b=0;b<4&&!accepted;b++){double alpha=ldexp(1.,-(int)(b/2));if(b%2)alpha=-alpha;TRY(trial(&pr,q,dir,alpha,radius,r,qt,et,&rr,&step,&accepted));if(accepted&&step<=cfg[10])accepted=0;}
   }
  }
  if(!accepted){term=1;break;}memcpy(q,qt,n*sizeof(double));it++;if(kind==3)esc++;path+=step;if(!isfinite(path)){s=VMAR_CIN_NONFINITE;goto done;}
  double *t=trace+8*it;t[0]=(double)it;t[1]=rr;t[2]=step;t[3]=d[0];t[4]=d[4];t[5]=lambda;t[6]=(double)kind;t[7]=(double)pr.evals;
 }
 buf[0]=term;buf[1]=(double)it;buf[2]=(double)pr.evals;buf[4]=r;buf[5]=d[0];buf[6]=d[4];buf[7]=d[6];buf[8]=d[7];buf[9]=lambda;buf[10]=(double)esc;buf[11]=path;if(n)memcpy(buf+12,q,n*sizeof(double));memcpy(buf+12+n,e,m*sizeof(double));memcpy(out,buf,sz*sizeof(double));
 done:free(buf);free(d);return s;
}
#undef TRY
