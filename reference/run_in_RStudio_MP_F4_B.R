local({
 root <- normalizePath(getwd(),mustWork=TRUE)
 work <- normalizePath(Sys.getenv("CIN_WORK",file.path(root,"build-mpf4b")),mustWork=TRUE)
 ev <- file.path(work,"evidence"); prefix <- file.path(work,"prefix")
 stopifnot(identical(readLines(file.path(ev,"native-pass.txt")),Sys.getenv("CIN_NATIVE_GATE", "MP-F4-B 0.3.0 NATIVE PASS")))
 # A runner checks installed SHA-256, then repeats its 1464 pose contrasts.
 source(file.path(root,"reference/run_in_RStudio_MP_F4_A.R"),local=TRUE,encoding="UTF-8")
 outdir <- file.path(root,"evidence",paste0("R-B-",format(Sys.time(),"%Y%m%d-%H%M%S")));dir.create(outdir,recursive=TRUE)
 ext <- switch(unname(Sys.info()["sysname"]),Darwin=".dylib",Linux=".so",stop("Sistema no contemplado"))
 lib <- file.path(prefix,"lib",paste0("libvmar_cinestart",ext));stopifnot(file.exists(lib))
 source(file.path(root,"bindings/R/native.R"),local=TRUE);dll <- cin_abrir(lib)
 I <- as.double(t(diag(3))); home <- function(to,from,t=c(0,0,0),R=diag(3)) c(as.double(base::t(R)),t,to,from)
 mat <- function(x) rbind(cbind(matrix(x[1:9],3,3,byrow=TRUE),x[10:12]),c(0,0,0,1))
 pack <- function(M,to,from) c(as.double(t(M[1:3,1:3])),M[1:3,4],to,from)
 delta <- function(k,a,q) {
  H <- diag(4)
  if(k==1L) { x<-a[1];y<-a[2];z<-a[3];K<-matrix(c(0,-z,y,z,0,-x,-y,x,0),3,3,byrow=TRUE);H[1:3,1:3]<-diag(3)+sin(q)*K+(1-cos(q))*(K%*%K) }
  if(k==2L) H[1:3,4]<-a*q
  H
 }
 ref <- function(f,p,k,a,h,q) {
  m<-length(f);oo<-vector("list",m);off<-integer(m);off[k!=0]<-seq_len(sum(k!=0));done<-rep(FALSE,m)
  while(!all(done)) { old<-sum(done); for(i in seq_len(m)) if(!done[i]&&(p[i]<0L||done[p[i]+1L])) {oo[[i]]<-if(p[i]<0L)mat(h[i,]) else oo[[p[i]+1L]]%*%mat(h[i,])%*%delta(k[i],a[i,],if(off[i])q[off[i]] else 0);done[i]<-TRUE};stopifnot(sum(done)>old) }
  oo
 }
 rows<-list();record<-function(caso,op,x,y,tol=3e-10){err<-abs(x-y); rows[[length(rows)+1L]]<<-data.frame(caso=caso,op=op,componente=seq_along(x),actual=x,referencia=y,error=err,pass=is.finite(err)&err<=tol)}
 check <- function(caso,f,p,k,a,h,q) {
  rr<-ref(f,p,k,a,h,q); actual<-cin_fk(dll,f,p,k,a,h,q);world<-h[which(p<0),13]
  for(i in seq_along(f)) { expected<-pack(rr[[i]],world,f[i]);record(caso,"fk",actual[i,],expected,c(rep(3e-10,12),0,0));record(caso,"punto",cin_punto(dll,actual[i,],c(.2,-.4,.7)),as.vector(rr[[i]]%*%c(.2,-.4,.7,1))[1:3]) }
  j<-length(f);record(caso,"relativa",cin_relativa(dll,actual[1,],actual[j,]),pack(solve(rr[[1]])%*%rr[[j]],f[1],f[j]),c(rep(3e-10,12),0,0))
  invisible(actual)
 }
 f<-c(30L,40L,20L,10L);p<-c(2L,3L,3L,-1L);k<-c(1L,2L,1L,0L);a<-rbind(c(0,0,1),c(1,0,0),c(0,0,1),c(0,0,0));h<-rbind(home(20,30,c(1.5,0,0)),home(10,40,c(0,2,0)),home(10,20),home(10,10))
 for(u in seq(-1.25,1.25,by=.25))for(v in seq(-1.25,1.25,by=.25)) { id<-paste("2R",u,v,sep="/");r<-check(id,f,p,k,a,h,c(v,.25,u));record(id,"analitico_2R",cin_punto(dll,r[1,],c(1,0,0)),c(1.5*cos(u)+cos(u+v),1.5*sin(u)+sin(u+v),0),1e-12) }
 set.seed(431)
 for(n in c(1L,3L,16L,17L,32L,64L,128L,256L))for(chain in c(TRUE,FALSE)) {
  pp<-c(-1L,if(n>1L) vapply(seq_len(n-1L),function(i) if(chain) i-1L else sample.int(i,1)-1L,integer(1)) else integer());kk<-c(0L,if(n>1L)sample(0:2,n-1L,replace=TRUE) else integer());aa<-matrix(0,n,3);hh<-matrix(0,n,14);qq<-stats::runif(n,-.7,.7)
  for(i in seq_len(n)) { if(kk[i]) { ax<-stats::runif(3,-1,1);aa[i,]<-ax/sqrt(sum(ax^2)) };z<-.13*i; R<-matrix(c(1,0,0,0,cos(z),-sin(z),0,sin(z),cos(z)),3,3,byrow=TRUE);hh[i,]<-home(if(i==1L)999 else pp[i]+1L,i,c(.02,-.03,.01),R) }
  perm<-sample.int(n); p2<-ifelse(pp[perm]<0,-1L,match(pp[perm]+1L,perm)-1L);k2<-kk[perm];check(paste(if(chain)"chain" else "tree",n,sep="/"),perm,p2,k2,aa[perm,,drop=FALSE],hh[perm,,drop=FALSE],qq[perm][k2!=0L])
 }
 # Explicit rejection of bad q length and NaN.
 for(i in 1:2){ bad<-if(i==1)c(.2,.3) else c(NaN,.2,.3); rejected<-inherits(try(cin_fk(dll,f,p,k,a,h,bad),silent=TRUE),"try-error");record(paste0("reject/",i),"contrato",as.double(rejected),1,0) }
 tabla<-do.call(rbind,rows);utils::write.csv(tabla,file.path(outdir,"R_B.csv"),row.names=FALSE);stopifnot(all(tabla$pass));cat("R independent FK oracle:",sum(tabla$pass),"/",nrow(tabla),"PASS\nEvidence:",outdir,"\n")
})
