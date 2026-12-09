#include <vmar_cinestart/diagnostic.h>
#include <vmar_numalg/spectral.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
static vmar_na_mat mat(const double *p,size_t m,size_t n){return (vmar_na_mat){p,m,n,n,1,m*n};}
static vmar_na_mat_mut mut(double *p,size_t m,size_t n){return (vmar_na_mat_mut){p,m,n,n,1,m*n};}
size_t vmar_cin_diagnostic_size(size_t m,size_t n){if(!m||m>VMAR_CIN_TASK_MAX||n>=VMAR_CIN_MAX_BODIES)return 0;size_t k=m<n?m:n;return VMAR_CIN_D_META+k+m*k+k*n+2*n*m+m*m+n+m;}
static int all_finite(const double *p,size_t n){for(size_t i=0;i<n;i++)if(!isfinite(p[i]))return 0;return 1;}
#define NA(expr) do{ns=(expr);if(ns!=VMAR_NA_OK){status=VMAR_CIN_NUMALG;goto done;}}while(0)
vmar_cin_status vmar_cin_diagnostic(size_t m,size_t n,const double *j,size_t jc,const double *ts,size_t tc,const double *qs,size_t sc,size_t expected,double atol,double rtol,double near,double lambda,const double *z,size_t zc,const double *y,size_t yc,double *out,size_t oc,int *numalg){
 size_t len=vmar_cin_diagnostic_size(m,n),k=m<n?m:n;
 if(numalg)*numalg=0;
 if(!len||!out||!ts||!y||!numalg||expected>k||jc!=m*n||tc!=m||sc!=n||zc!=n||yc!=m||(n&&(!j||!qs||!z)))return VMAR_CIN_ARGUMENT;
 if(oc<len)return VMAR_CIN_CAPACITY;
 if(!isfinite(atol)||!isfinite(rtol)||!isfinite(near)||!isfinite(lambda)||!all_finite(j,jc)||!all_finite(ts,tc)||!all_finite(qs,sc)||!all_finite(z,zc)||!all_finite(y,yc))return VMAR_CIN_NONFINITE;
 if(atol<0||rtol<0||near<=0||near>1||lambda<=0)return VMAR_CIN_ARGUMENT;
 for(size_t i=0;i<m;i++)if(ts[i]<=0)return VMAR_CIN_ARGUMENT;
 for(size_t i=0;i<n;i++)if(qs[i]<=0)return VMAR_CIN_ARGUMENT;
 double *buf=calloc(len,sizeof(double)),*work=NULL,*a=NULL;size_t *ix=NULL;vmar_na_status ns=VMAR_NA_OK;vmar_cin_status status=VMAR_CIN_OK;
 if(!buf)return VMAR_CIN_CAPACITY;
 double *s=buf+VMAR_CIN_D_META,*u=s+k,*vt=u+m*k,*pinv=vt+k*n,*damp=pinv+n*m,*pt=damp+n*m,*pn=pt+m*m,*py=pn+n;
 vmar_na_rank_info rank={0,atol};vmar_na_spectral_quality qual={0};
 if(n){
  a=malloc(m*n*sizeof(double));if(!a){status=VMAR_CIN_CAPACITY;goto done;}
  for(size_t i=0;i<m;i++)for(size_t h=0;h<n;h++){
   /* Scales combine in extended range where available; no silent overflow. */
   int e1,e2,e3;long double f1=frexpl(ts[i],&e1),f2=frexpl(j[i*n+h],&e2),f3=frexpl(qs[h],&e3);
   long double v=scalbnl(f1*f2*f3,e1+e2+e3);
   double d=(double)v;if(!isfinite(d)||(j[i*n+h]!=0&&d==0)){status=VMAR_CIN_NONFINITE;goto done;}a[i*n+h]=d;
  }
  size_t wc,ic;NA(vmar_nac_workspace_required(m,n,m,&wc,&ic));
  work=malloc(wc*sizeof(double));ix=malloc(ic*sizeof(size_t));if(!work||!ix){status=VMAR_CIN_CAPACITY;goto done;}
  vmar_na_work w={{work,wc},ix,ic};vmar_na_rank_policy pol={atol,rtol};
  NA(vmar_nac_svd(mat(a,m,n),(vmar_na_spectral_config){1e-14,256},mut(u,m,k),(vmar_na_vec_mut){s,k,1,k},mut(vt,k,n),&qual,w));
  vmar_na_vec sig={s,k,1,k};vmar_na_mat U=mat(u,m,k),V=mat(vt,k,n);double eye[36]={0};for(size_t i=0;i<m;i++)eye[i*m+i]=1;
  NA(vmar_nac_rank(sig,pol,&rank));
  NA(vmar_nac_pinv(U,sig,V,pol,mut(pinv,n,m),w));
  NA(vmar_nac_tikhonov(U,sig,V,lambda,mat(eye,m,m),mut(damp,n,m),w));
  NA(vmar_nac_project(U,sig,V,pol,VMAR_NA_COL,mat(eye,m,m),mut(pt,m,m),w));
  NA(vmar_nac_project(U,sig,V,pol,VMAR_NA_RIGHT_NULL,mat(z,n,1),mut(pn,n,1),w));
  NA(vmar_nac_project(U,sig,V,pol,VMAR_NA_COL,mat(y,m,1),mut(py,m,1),w));
 }
 size_t r=rank.rank;double ratio=expected&&k&&s[0]>0?s[expected-1]/s[0]:0;
 double logvol=-INFINITY;if(r==m){logvol=0;for(size_t i=0;i<m;i++)logvol+=log(s[i]);}
 buf[0]=(double)r;buf[1]=(double)expected;buf[2]=(double)(m-r);buf[3]=(double)(n-r);
 buf[4]=r<expected?2:r>expected?3:(expected&&ratio<=near?1:0);
 buf[5]=rank.threshold;buf[6]=k?s[0]:0;buf[7]=r?s[r-1]:0;buf[8]=r?s[0]/s[r-1]:INFINITY;buf[9]=r==m?s[0]/s[m-1]:INFINITY;
 buf[10]=logvol;buf[11]=ratio;buf[12]=qual.reconstruction;buf[13]=qual.orthogonality_left;buf[14]=qual.orthogonality_right;
 memcpy(out,buf,len*sizeof(double));
 done: *numalg=(int)ns;free(ix);free(work);free(a);free(buf);return status;
}
#undef NA
void vmar_cin_diagnostic_bridge(int *m,int *n,double *j,int *jc,double *ts,int *tc,double *qs,int *sc,int *expected,double *cfg,double *z,int *zc,double *y,int *yc,double *out,int *oc,int *status,int *numalg){
 if(!status)return;
 if(!m||!n||!jc||!tc||!sc||!expected||!cfg||!zc||!yc||!oc||!numalg||*m<0||*n<0||*jc<0||*tc<0||*sc<0||*expected<0||*zc<0||*yc<0||*oc<0){*status=VMAR_CIN_ARGUMENT;return;}
 *status=vmar_cin_diagnostic((size_t)*m,(size_t)*n,j,(size_t)*jc,ts,(size_t)*tc,qs,(size_t)*sc,(size_t)*expected,cfg[0],cfg[1],cfg[2],cfg[3],z,(size_t)*zc,y,(size_t)*yc,out,(size_t)*oc,numalg);
}
