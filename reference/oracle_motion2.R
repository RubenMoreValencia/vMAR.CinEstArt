# Independent homogeneous-transform derivatives; base R only.
# Usage: Rscript oracle_motion2.R <installed-R-library-directory> <csv-output>
args <- commandArgs(trailingOnly=TRUE)
stopifnot(length(args)==2L)
library(vmar.cinestart,lib.loc=args[1])
stopifnot(as.character(utils::packageVersion('vmar.cinestart'))=='1.1.0')
rows<-list()
record<-function(case,op,body,x,y,tol=2e-10){x<-as.double(x);y<-as.double(y);stopifnot(length(x)==length(y));e<-abs(x-y);lim<-tol*pmax(1,abs(y));rows[[length(rows)+1L]]<<-data.frame(case,op,body,component=seq_along(x),actual=x,reference=y,error=e,tolerance=lim,pass=is.finite(e)&e<=lim)}
skew<-function(x)matrix(c(0,-x[3],x[2],x[3],0,-x[1],-x[2],x[1],0),3,byrow=TRUE)
mat<-function(h)rbind(cbind(matrix(h[1:9],3,byrow=TRUE),h[10:12]),c(0,0,0,1))
pack<-function(T,to,from)c(as.double(t(T[1:3,1:3])),T[1:3,4],to,from)
vee<-function(T)c(T[3,2],T[1,3],T[2,1],T[1:3,4])
ref<-function(par,k,axes,h,q,v,a){
 n<-length(par);off<-integer(n);off[k!=0]<-seq_len(sum(k!=0));T<-D<-DD<-vector('list',n);root<-which(par<0);T[[root]]<-mat(h[root,]);D[[root]]<-DD[[root]]<-matrix(0,4,4)
 pending<-setdiff(seq_len(n),root)
 while(length(pending)){
  ready<-pending[vapply(pending,function(i)!is.null(T[[par[i]+1L]]),logical(1))];stopifnot(length(ready)>0)
  for(i in ready){j<-par[i]+1L;L<-diag(4);S<-matrix(0,4,4);vv<-aa<-0
   if(k[i]!=0){x<-q[off[i]];vv<-v[off[i]];aa<-a[off[i]];if(k[i]==1){K<-skew(axes[i,]);L[1:3,1:3]<-diag(3)+sin(x)*K+(1-cos(x))*(K%*%K);S[1:3,1:3]<-K}else{L[1:3,4]<-axes[i,]*x;S[1:3,4]<-axes[i,]}}
   L<-mat(h[i,])%*%L;Ld<-vv*(L%*%S);Ldd<-aa*(L%*%S)+vv^2*(L%*%S%*%S)
   T[[i]]<-T[[j]]%*%L;D[[i]]<-D[[j]]%*%L+T[[j]]%*%Ld;DD[[i]]<-DD[[j]]%*%L+2*D[[j]]%*%Ld+T[[j]]%*%Ldd
  };pending<-setdiff(pending,ready)
 }
 V<-A<-matrix(0,n,6);for(i in seq_len(n)){U<-solve(T[[i]]);B<-U%*%D[[i]];V[i,]<-vee(B);A[i,]<-vee(U%*%DD[[i]]-B%*%B)}
 list(T=T,D=D,DD=DD,V=V,A=A)
}
run<-function(id,f,par,k,ax,h,q,v,a){
 r<-cin_movimiento2(f,par,k,ax,h,q,v,a);z<-cin_movimiento2(f,par,k,ax,h,q,v,rep(0,length(q)))
 b<-ref(par,k,ax,h,q,v,a);b0<-ref(par,k,ax,h,q,v,rep(0,length(q)));w<-h[which(par<0),13];p<-if(id=='2R')c(1,0,0)else c(.2,-.4,.7)
 for(i in seq_along(f)){
  record(id,'pose',i,r$pose[i,],pack(b$T[[i]],w,f[i]));record(id,'velocity',i,r$velocity[i,],b$V[i,]);record(id,'acceleration',i,r$acceleration[i,],b$A[i,]);record(id,'bias',i,r$bias[i,],b0$A[i,]);record(id,'bias_identity',i,r$bias[i,],z$acceleration[i,]);
  pa<-cin_aceleracion_punto(r$pose[i,],r$velocity[i,],r$acceleration[i,],p);pb<-cin_aceleracion_punto(r$pose[i,],r$velocity[i,],r$bias[i,],p)
  record(id,'point_velocity',i,pa$velocity,(b$D[[i]]%*%c(p,1))[1:3]);record(id,'point_acceleration',i,pa$acceleration,(b$DD[[i]]%*%c(p,1))[1:3]);record(id,'point_bias',i,pb$acceleration,(b0$DD[[i]]%*%c(p,1))[1:3]);
  if(i %in% c(1L,length(f),which(par<0))){J<-cin_jacobianos(f,par,k,ax,h,q,i-1L,p);record(id,'A_minus_bias',i,r$acceleration[i,]-r$bias[i,],if(length(a)) as.double(J[4:9,,drop=FALSE]%*%a) else numeric(6))}
  if(id=='2R'&&i==3)record(id,'analytic',i,pa$acceleration,c(-10.5,.3,0))
 }
}
I<-as.double(diag(3));run('2R',1:3,c(-1L,0L,1L),c(0L,1L,1L),rbind(c(0,0,0),c(0,0,1),c(0,0,1)),rbind(c(I,0,0,0,1,1),c(I,0,0,0,1,2),c(I,1.5,0,0,2,3)),c(0,0),c(1,2),c(.4,-.7))
set.seed(20261209)
for(n in c(1L,2L,3L,8L,17L,64L,256L))for(shape in c('chain','tree')){
 par<-c(-1L,if(shape=='chain')seq_len(n-1L)-1L else (seq_len(n-1L)-1L)%/%2L);k<-c(0L,sample(0:2,n-1L,replace=TRUE));ax<-matrix(stats::rnorm(3*n),n,3);ax<-ax/sqrt(rowSums(ax^2));ax[k==0,]<-0
 h<-matrix(0,n,14);for(i in seq_len(n)){x<-.13*i;R<-matrix(c(1,0,0,0,cos(x),-sin(x),0,sin(x),cos(x)),3,byrow=TRUE);h[i,]<-c(as.double(t(R)),.02,-.03,.01,if(i==1)999 else par[i]+1L,i)}
 q<-stats::runif(n,-.5,.5);v<-stats::runif(n,-.5,.5);a<-stats::runif(n,-.5,.5);perm<-sample.int(n);p2<-vapply(par[perm],function(x)if(x<0)-1L else match(x+1L,perm)-1L,integer(1));mov<-perm[k[perm]!=0];run(paste(shape,n),perm,p2,k[perm],ax[perm,,drop=FALSE],h[perm,,drop=FALSE],q[mov],v[mov],a[mov])
}
tab<-do.call(rbind,rows);utils::write.csv(tab,args[2],row.names=FALSE);print(table(tab$op,tab$pass));stopifnot(all(tab$pass));cat('EXT-A R independent native oracle:',sum(tab$pass),'/',nrow(tab),'PASS\n')
