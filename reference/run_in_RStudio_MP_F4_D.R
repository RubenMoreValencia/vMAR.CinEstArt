local({
 root<-normalizePath(getwd(),mustWork=TRUE);work<-normalizePath(Sys.getenv("CIN_WORK",file.path(root,"build-mpf4d")),mustWork=TRUE)
 gate<-Sys.getenv("CIN_NATIVE_GATE","MP-F4-D 0.5.0 NATIVE PASS");stopifnot(identical(readLines(file.path(work,"evidence/native-pass.txt")),gate))
 old<-Sys.getenv(c("CIN_WORK","CIN_NATIVE_GATE"),unset=NA_character_);Sys.setenv(CIN_WORK=work,CIN_NATIVE_GATE=gate)
 tryCatch(source(file.path(root,"reference/run_in_RStudio_MP_F4_C.R"),local=TRUE,encoding="UTF-8"),finally={for(i in seq_along(old))if(is.na(old[i]))Sys.unsetenv(names(old)[i])else do.call(Sys.setenv,stats::setNames(list(old[i]),names(old)[i]))})
 ext<-switch(unname(Sys.info()["sysname"]),Darwin=".dylib",Linux=".so",stop("Sistema no contemplado"));lib<-file.path(work,"prefix/lib",paste0("libvmar_cinestart",ext))
 source(file.path(root,"bindings/R/native.R"),local=TRUE);source(file.path(root,"bindings/R/diagnostic.R"),local=TRUE);dll<-cin_abrir(lib)
 outdir<-file.path(root,"evidence",paste0("R-D-",format(Sys.time(),"%Y%m%d-%H%M%S")));dir.create(outdir,recursive=TRUE)
 rows<-list();record<-function(id,op,a,b,tol=2e-9){a<-as.double(a);b<-as.double(b);stopifnot(length(a)==length(b));if(!length(a))return(invisible(NULL));err<-ifelse(a==b,0,abs(a-b));rows[[length(rows)+1L]]<<-data.frame(case=id,operation=op,component=seq_along(a),actual=a,reference=b,error=err,rtol=tol,pass=is.finite(err)&err<=tol*pmax(1,abs(b)))}
 check<-function(id,J,ts,qs,expected,lambda=.03,atol=1e-12,rtol=1e-10,cerca=1e-3){
  m<-nrow(J);n<-ncol(J);k<-min(m,n);z<-stats::rnorm(n);y<-stats::rnorm(m);A<-J;if(n)A<-sweep(sweep(J,1,ts,"*"),2,qs,"*")
  d<-cin_diagnostico(dll,J,ts,qs,expected,z,y,atol,rtol,cerca,lambda)
  if(n){s<-svd(A,nu=k,nv=k);U<-s$u;V<-s$v;sig<-s$d}else{sig<-numeric();U<-matrix(0,m,0);V<-matrix(0,0,0)}
  tau<-max(atol,if(k)rtol*sig[1]else 0);r<-sum(sig>tau);ii<-seq_len(r);ur<-U[,ii,drop=FALSE];vr<-V[,ii,drop=FALSE];sr<-sig[ii];P<-tcrossprod(ur);Q<-diag(n)-tcrossprod(vr);plus<-if(r)vr%*%diag(1/sr,nrow=r)%*%t(ur)else matrix(0,n,m);damp<-if(k)V%*%diag(sig/(sig^2+lambda^2),nrow=k)%*%t(U)else matrix(0,n,m)
  ratio<-if(expected&&sig[1]>0)sig[expected]/sig[1]else 0;cl<-if(r<expected)2 else if(r>expected)3 else as.integer(expected>0&&ratio<=cerca)
  record(id,"metadata",unlist(d[1:12]),c(r,expected,m-r,n-r,cl,tau,if(k)sig[1]else 0,if(r)sig[r]else 0,if(r)sig[1]/sig[r]else Inf,if(r==m)sig[1]/sig[m]else Inf,if(r==m)sum(log(sig))else -Inf,ratio));record(id,"spectrum",d$sigma,sig)
  record(id,"reconstruction",if(k)d$U%*%diag(d$sigma,nrow=k)%*%d$Vt else matrix(0,m,n),A);record(id,"pinv",d$pinv,plus);record(id,"damping",d$damped,damp);record(id,"projector",d$task_projector,P);record(id,"null_action",d$null_action,Q%*%z);record(id,"task_action",d$task_action,P%*%y);record(id,"idempotence",d$task_projector%*%d$task_projector,d$task_projector)
  d
 }
 set.seed(540)
 for(shape in list(c(1,0),c(3,0),c(1,1),c(2,2),c(3,2),c(2,3),c(6,6),c(6,16),c(3,64),c(6,255))){m<-shape[1];n<-shape[2];for(i in 0:2){J<-matrix(stats::rnorm(m*n),m,n);if(i==1&&n){J[m,]<-0;J[,n]<-0};if(i==2)J[]<-0;check(paste(m,n,i,sep="/"),J,exp(stats::runif(m,-1,1)),exp(stats::runif(n,-1,1)),min(m,n))}}
 home<-function(to,from,t=c(0,0,0))c(as.double(diag(3)),t,to,from)
 f<-c(1L,2L,3L);p<-c(-1L,0L,1L);k<-c(0L,1L,1L);axes<-rbind(c(0,0,0),c(0,0,1),c(0,0,1));h<-rbind(home(1,1),home(1,2),home(2,3,c(1.5,0,0)))
 for(b in c(0,1e-5,.001,.03,.2,1,pi/2,pi)){
  a<-.35;exact<-rbind(c(-1.5*sin(a)-sin(a+b),-sin(a+b)),c(1.5*cos(a)+cos(a+b),cos(a+b)));J<-cin_jacobianos(dll,f,p,k,axes,h,c(a,b),2L,c(1,0,0))[1:2,,drop=FALSE];record(paste0("chain/",b),"C_jacobian",J,exact,1e-12)
  for(lambda in c(.001,.03,.3)){d<-check(paste("chain",b,lambda,sep="/"),J,c(1,1),c(1,1),2,lambda);record(paste0("chain/",b),"C_D_spectrum",d$sigma,svd(exact,nu=0,nv=0)$d)}
 }
 J<-matrix(c(.2,-.4,1,2),2);d1<-check("metric/base",J,c(1,1),c(1,1),2);d2<-check("metric/units",diag(c(1000,1))%*%J,c(.001,1),c(1,1),2);record("metric","unit_invariance",d1$sigma,d2$sigma)
 for(t in c(0,1e-12,1.0001e-12,1e-8))check(paste0("threshold/",t),diag(c(1,t)),c(1,1),c(1,1),2,rtol=0)
 for(i in 1:2){rejected<-inherits(try(cin_diagnostico(dll,diag(2),if(i==1)c(0,1)else c(1,1),c(1,1),2,c(0,1),c(1,1),lambda=if(i==2)0 else .1),silent=TRUE),"try-error");record(paste0("reject/",i),"contract",as.double(rejected),1,0)}
 tabla<-do.call(rbind,rows);utils::write.csv(tabla,file.path(outdir,"R_D.csv"),row.names=FALSE);print(table(tabla$operation,tabla$pass));stopifnot(all(tabla$pass));cat("R independent diagnostic oracle:",sum(tabla$pass),"/",nrow(tabla),"PASS\nEvidence:",outdir,"\n")
})
