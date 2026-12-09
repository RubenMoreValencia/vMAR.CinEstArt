local({
 root<-normalizePath(getwd(),mustWork=TRUE)
 work<-normalizePath(Sys.getenv("CIN_WORK",file.path(root,"build-mpf4c")),mustWork=TRUE)
 ev<-file.path(work,"evidence");prefix<-file.path(work,"prefix")
 gate<-Sys.getenv("CIN_NATIVE_GATE","MP-F4-C 0.4.0 NATIVE PASS")
 stopifnot(identical(readLines(file.path(ev,"native-pass.txt")),gate))
 # Reuse both historical R oracles, with the verified C receipt and prefix.
 old<-Sys.getenv(c("CIN_WORK","CIN_NATIVE_GATE"),unset=NA_character_)
 Sys.setenv(CIN_WORK=work,CIN_NATIVE_GATE=gate)
 tryCatch(source(file.path(root,"reference/run_in_RStudio_MP_F4_B.R"),local=TRUE,encoding="UTF-8"),finally={
  for(i in seq_along(old))if(is.na(old[i]))Sys.unsetenv(names(old)[i])else do.call(Sys.setenv,stats::setNames(list(old[i]),names(old)[i]))
 })
 ext<-switch(unname(Sys.info()["sysname"]),Darwin=".dylib",Linux=".so",stop("Sistema no contemplado"))
 lib<-file.path(prefix,"lib",paste0("libvmar_cinestart",ext));stopifnot(file.exists(lib))
 source(file.path(root,"bindings/R/native.R"),local=TRUE,encoding="UTF-8");dll<-cin_abrir(lib)
 outdir<-file.path(root,"evidence",paste0("R-C-",format(Sys.time(),"%Y%m%d-%H%M%S")));dir.create(outdir,recursive=TRUE)
 # Independent reference only: homogeneous matrices, Rodrigues, analytical
 # axes and central differences. No native FK used as reference.
 home<-function(to,from,t=c(0,0,0),R=diag(3))c(as.double(base::t(R)),t,to,from)
 mat<-function(x)rbind(cbind(matrix(x[1:9],3,3,byrow=TRUE),x[10:12]),c(0,0,0,1))
 delta<-function(k,a,q){H<-diag(4);if(k==1L){x<-a[1];y<-a[2];z<-a[3];K<-matrix(c(0,-z,y,z,0,-x,-y,x,0),3,3,byrow=TRUE);H[1:3,1:3]<-diag(3)+sin(q)*K+(1-cos(q))*(K%*%K)};if(k==2L)H[1:3,4]<-q*a;H}
 ref_model<-function(f,p,k,a,h,q){
  n<-length(f);oo<-vector("list",n);off<-integer(n);off[k!=0L]<-seq_len(sum(k!=0L));done<-rep(FALSE,n)
  while(!all(done)){old<-sum(done);for(i in seq_len(n))if(!done[i]&&(p[i]<0L||done[p[i]+1L])){oo[[i]]<-if(p[i]<0L)mat(h[i,])else oo[[p[i]+1L]]%*%mat(h[i,])%*%delta(k[i],a[i,],if(off[i])q[off[i]]else 0);done[i]<-TRUE};stopifnot(sum(done)>old)}
  oo
 }
 cross<-function(a,b)c(a[2]*b[3]-a[3]*b[2],a[3]*b[1]-a[1]*b[3],a[1]*b[2]-a[2]*b[1])
 act<-function(T,p)as.vector(T%*%c(p,1))[1:3]
 jac_ref<-function(p,k,a,ref,target,pt){
  n<-length(k);m<-sum(k!=0L);off<-integer(n);off[k!=0L]<-seq_len(m);J<-matrix(0,15L,m);T<-ref[[target]];R<-T[1:3,1:3];t0<-T[1:3,4];y<-act(T,pt);i<-target
  while(i>0L){if(k[i]!=0L){P<-ref[[i]];ax<-as.vector(P[1:3,1:3]%*%a[i,]);omega<-if(k[i]==1L)ax else c(0,0,0);lin<-if(k[i]==1L)cross(P[1:3,4],omega)else ax;J[,off[i]]<-c(lin+cross(omega,y),as.vector(crossprod(R,omega)),as.vector(crossprod(R,lin+cross(omega,t0))),omega,lin)};i<-p[i]+1L}
  J
 }
 vee<-function(A)c((A[3,2]-A[2,3])/2,(A[1,3]-A[3,1])/2,(A[2,1]-A[1,2])/2,A[1:3,4])
 fd<-function(T,Tp,Tm,pt,eps){dT<-(Tp-Tm)/(2*eps);Ti<-solve(T);c((act(Tp,pt)-act(Tm,pt))/(2*eps),vee(Ti%*%dT),vee(dT%*%Ti))}
 rows<-list();record<-function(caso,op,x,y,tol=3e-9){x<-as.double(x);y<-as.double(y);stopifnot(length(x)==length(y));if(!length(x))return(invisible(NULL));err<-abs(x-y);rows[[length(rows)+1L]]<<-data.frame(caso=caso,op=op,componente=seq_along(x),actual=x,referencia=y,error=err,atol=tol,pass=is.finite(err)&err<=tol)}
 check<-function(caso,f,p,k,a,h,q){
  ref<-ref_model(f,p,k,a,h,q);n<-length(f);m<-length(q);nd<-if(caso=="chain/256")32L else 3L
  D<-matrix(stats::runif(m*nd,-.2,.2),m,nd);v<-D[,1L];pt<-c(.2,-.4,.7);eps<-2e-6
  plus<-ref_model(f,p,k,a,h,q+eps*v);minus<-ref_model(f,p,k,a,h,q-eps*v)
  V<-cin_velocidades(dll,f,p,k,a,h,q,v)
  depth<-vapply(seq_len(n),function(i){d<-0L;while(p[i]>=0L){d<-d+1L;i<-p[i]+1L};d},integer(1));targets<-unique(c(1L,n,which(p<0L),which.max(depth)))
  for(i in seq_len(n)){
   J<-jac_ref(p,k,a,ref,i,pt);expected<-as.vector(J%*%v);dref<-fd(ref[[i]],plus[[i]],minus[[i]],pt,eps)
   id<-paste(caso,i,sep="/");record(id,"reference_FD",expected,dref,2e-6);record(id,"velocity",V[i,],expected[4:15])
   if(i%in%targets){
    actual<-cin_jacobianos(dll,f,p,k,a,h,q,i-1L,pt);tang<-cin_tangentes(dll,f,p,k,a,h,q,i-1L,pt,D)
    record(id,"jacobian",actual,J);record(id,"tangent",tang,J%*%D);record(id,"native_FD",tang[,1L],dref,2e-6)
    if(m){zero<-which(colSums(abs(J))==0);if(length(zero))record(id,"zero_columns",actual[,zero,drop=FALSE],J[,zero,drop=FALSE],0)}
   }
  }
  if(startsWith(caso,"2R/")){u<-q[3];w<-q[1];s<-sin(u+w);c0<-cos(u+w);J<-cin_jacobianos(dll,f,p,k,a,h,q,0L,c(1,0,0));expected<-rbind(c(-s,0,-1.5*sin(u)-s),c(c0,0,1.5*cos(u)+c0),c(0,0,0));record(caso,"analytic_2R",J[1:3,,drop=FALSE],expected,1e-12)}
 }
 set.seed(440)
 f<-c(30L,40L,20L,10L);p<-c(2L,3L,3L,-1L);k<-c(1L,2L,1L,0L);a<-rbind(c(0,0,1),c(1,0,0),c(0,0,1),c(0,0,0));h<-rbind(home(20,30,c(1.5,0,0)),home(10,40,c(0,2,0)),home(10,20),home(10,10))
 for(u in seq(-1.25,1.25,by=.25))for(w in seq(-1.25,1.25,by=.25))check(paste("2R",u,w,sep="/"),f,p,k,a,h,c(w,.25,u))
 for(n in c(1L,3L,16L,17L,32L,64L,128L,256L))for(chain in c(TRUE,FALSE)){
  pp<-c(-1L,if(n>1L)vapply(seq_len(n-1L),function(i)if(chain)i-1L else sample.int(i,1)-1L,integer(1))else integer());kk<-c(0L,if(n>1L)sample(0:2,n-1L,replace=TRUE)else integer());aa<-matrix(0,n,3);hh<-matrix(0,n,14);qq<-stats::runif(n,-.7,.7)
  for(i in seq_len(n)){if(kk[i]){ax<-stats::runif(3,-1,1);aa[i,]<-ax/sqrt(sum(ax^2))};z<-.13*i;R<-matrix(c(1,0,0,0,cos(z),-sin(z),0,sin(z),cos(z)),3,3,byrow=TRUE);hh[i,]<-home(if(i==1L)999 else pp[i]+1L,i,c(.02,-.03,.01),R)}
  perm<-sample.int(n);p2<-ifelse(pp[perm]<0,-1L,match(pp[perm]+1L,perm)-1L);k2<-kk[perm];check(paste(if(chain)"chain" else "tree",n,sep="/"),perm,p2,k2,aa[perm,,drop=FALSE],hh[perm,,drop=FALSE],qq[perm][k2!=0L])
 }
 # Rejections via native bridge. No reinterpretation as numerical results.
 q<-c(.2,.3,.4);pt<-c(1,0,0)
 tests<-list(function()cin_jacobianos(dll,f,p,k,a,h,q[-1],0L,pt),function()cin_jacobianos(dll,f,p,k,a,h,q,4L,pt),function()cin_jacobianos(dll,f,p,k,a,h,q,0L,c(NaN,0,0)),function()cin_tangentes(dll,f,p,k,a,h,q,0L,pt,matrix(c(0,NaN,0),3,1)),function()cin_velocidades(dll,f,p,k,a,h,q,c(0,NaN,0)))
 for(i in seq_along(tests))record(paste0("reject/",i),"contract",as.double(inherits(try(tests[[i]](),silent=TRUE),"try-error")),1,0)
 tabla<-do.call(rbind,rows);utils::write.csv(tabla,file.path(outdir,"R_C.csv"),row.names=FALSE);writeLines(c(paste("library",lib),paste("gate",gate)),file.path(outdir,"runner-info.log"));print(table(tabla$op,tabla$pass));stopifnot(all(tabla$pass));cat("R independent differential oracle:",sum(tabla$pass),"/",nrow(tabla),"PASS\nEvidence:",outdir,"\n")
})
