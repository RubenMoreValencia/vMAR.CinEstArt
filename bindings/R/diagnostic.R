# Direct native binding, all outputs in normalized coordinates, no fallback.
cin_diagnostico <- function(dll,J,escala_tarea,escala_articular,rango_esperado,z,y,atol=1e-12,rtol=1e-10,cerca=1e-3,lambda=.01) {
  stopifnot(is.matrix(J),is.numeric(J));m<-nrow(J);n<-ncol(J);k<-min(m,n)
  stopifnot(m>=1L,m<=6L,n>=0L,n<=255L,length(escala_tarea)==m,length(escala_articular)==n,length(z)==n,length(y)==m,length(rango_esperado)==1L,is.finite(rango_esperado),rango_esperado==trunc(rango_esperado),rango_esperado>=0,rango_esperado<=k,all(lengths(list(atol,rtol,cerca,lambda))==1L))
  cap<-15L+k+m*k+k*n+2L*n*m+m*m+n+m
  r<-.C(getNativeSymbolInfo("vmar_cin_diagnostic_bridge",dll)$address,m=as.integer(m),n=as.integer(n),J=as.double(t(J)),jc=as.integer(m*n),ts=as.double(escala_tarea),tc=as.integer(m),qs=as.double(escala_articular),sc=as.integer(n),expected=as.integer(rango_esperado),cfg=as.double(c(atol,rtol,cerca,lambda)),z=as.double(z),zc=as.integer(n),y=as.double(y),yc=as.integer(m),out=double(cap),oc=as.integer(cap),status=0L,numalg=0L,NAOK=TRUE)
  if(r$status!=0L)stop("CinEstArt ",r$status,"; NumAlg ",r$numalg)
  names<-c("rank","expected","task_deficit","nullity","classification","threshold","sigma_max","retained_min","retained_condition","task_condition","log_task_volume","expected_ratio","reconstruction","orth_left","orth_right")
  out<-as.list(stats::setNames(r$out[seq_len(15L)],names));i<-15L
  take<-function(n){a<-r$out[i+seq_len(n)];i<<-i+n;a}
  mat<-function(m,n)matrix(take(m*n),m,n,byrow=TRUE)
  out$sigma<-take(k);out$U<-mat(m,k);out$Vt<-mat(k,n);out$pinv<-mat(n,m);out$damped<-mat(n,m);out$task_projector<-mat(m,m);out$null_action<-take(n);out$task_action<-take(m);stopifnot(i==cap);out
}
