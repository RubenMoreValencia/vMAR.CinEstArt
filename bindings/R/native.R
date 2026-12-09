# Direct native consumer, not an installed R package. No mathematical fallback.
cin_abrir <- function(ruta) dyn.load(normalizePath(ruta, mustWork=TRUE))
cin_entero <- function(x) {
  if (!is.numeric(x) || any(!is.finite(x) | x != trunc(x) | abs(x) > .Machine$integer.max)) stop("Enteros inválidos")
  as.integer(x)
}
cin_topologia <- function(dll, marcos, padres, tipos) {
  n <- length(marcos)
  stopifnot(n>=1L,n<=256L,length(padres)==n,length(tipos)==n)
  r <- .C(getNativeSymbolInfo("vmar_cin_topology_bridge",dll)$address, n=as.integer(n), marcos=cin_entero(marcos), padres=cin_entero(padres), tipos=cin_entero(tipos), orden=integer(n), offsets=integer(n), capacidad=as.integer(n), meta=integer(3), estado=0L)
  if(r$estado!=0L) stop("Estado nativo: ",r$estado)
  list(orden=r$orden, offsets=r$offsets, raiz=r$meta[1], nq=r$meta[2], nv=r$meta[3])
}
cin_twist <- function(dll,tipo,eje,q) {
  stopifnot(length(tipo)==1,length(eje)==3,length(q)==1)
  r <- .C(getNativeSymbolInfo("vmar_cin_twist_bridge",dll)$address, tipo=cin_entero(tipo), eje=as.double(eje), q=as.double(q), salida=double(6), estado=0L, NAOK=TRUE)
  if(r$estado!=0L) stop("Estado nativo: ",r$estado)
  r$salida
}
cin_pose <- function(dll,tipo,eje,q,home,marcos) {
  stopifnot(length(tipo)==1,length(eje)==3,length(q)==1,length(home)==12,length(marcos)==2)
  r <- .C(getNativeSymbolInfo("vmar_cin_pose_bridge",dll)$address, tipo=cin_entero(tipo), eje=as.double(eje), q=as.double(q), home=as.double(home), marcos=cin_entero(marcos), salida=double(12), estado=0L, geo=0L, NAOK=TRUE)
  if(r$estado!=0L) stop("Estado nativo: ",r$estado,"; GeoAlgSpa: ",r$geo)
  list(R=matrix(r$salida[1:9],3,3,byrow=TRUE),t=r$salida[10:12],marcos=marcos)
}
# FK arrays as rows by body (home n x 14, axes n x 3). q ordered by input.
cin_fk <- function(dll, marcos, padres, tipos, ejes, home, q) {
  n <- length(marcos); stopifnot(n>=1L,n<=256L,length(padres)==n,length(tipos)==n,
    is.matrix(ejes),identical(dim(ejes),c(n,3L)),is.matrix(home),identical(dim(home),c(n,14L)))
  a <- as.double(t(ejes)); h <- as.double(t(home)); q <- as.double(q)
  r <- .C(getNativeSymbolInfo("vmar_cin_fk_bridge",dll)$address,n=as.integer(n),marcos=cin_entero(marcos),padres=cin_entero(padres),tipos=cin_entero(tipos),ejes=a,ac=length(a),home=h,hc=length(h),q=if(length(q)) q else double(1),qc=length(q),salida=double(14*n),oc=as.integer(14*n),cuerpo=-1L,geo=0L,estado=0L,NAOK=TRUE)
  if(r$estado!=0L) stop("Estado nativo: ",r$estado,"; cuerpo: ",r$cuerpo,"; GeoAlgSpa: ",r$geo)
  matrix(r$salida,nrow=n,byrow=TRUE)
}
cin_relativa <- function(dll,a,b) {
  stopifnot(length(a)==14L,length(b)==14L)
  r <- .C(getNativeSymbolInfo("vmar_cin_relative_bridge",dll)$address,as.double(a),as.double(b),salida=double(14),estado=0L,geo=0L,NAOK=TRUE)
  if(r$estado!=0L) stop("Estado nativo: ",r$estado,"; GeoAlgSpa: ",r$geo)
  r$salida
}
cin_punto <- function(dll,pose,p) {
  stopifnot(length(pose)==14L,length(p)==3L)
  r <- .C(getNativeSymbolInfo("vmar_cin_point_bridge",dll)$address,as.double(pose),as.double(p),salida=double(3),estado=0L,geo=0L,NAOK=TRUE)
  if(r$estado!=0L) stop("Estado nativo: ",r$estado,"; GeoAlgSpa: ",r$geo)
  r$salida
}
# C: point (3 rows), body (6), spatial (6); twist order angular-linear.
cin_diff <- function(dll,op,marcos,padres,tipos,ejes,home,q,cuerpo,p,D,nd) {
  n<-length(marcos);m<-length(q)
  stopifnot(n>=1L,n<=256L,m<256L,length(padres)==n,length(tipos)==n,
    is.matrix(ejes),identical(dim(ejes),c(n,3L)),is.matrix(home),identical(dim(home),c(n,14L)),
    length(cuerpo)==1L,length(p)==(if(op==3L)0L else 3L),
    nd>=0L,nd<=32L,is.matrix(D),identical(dim(D),c(m,nd)))
  a<-as.double(base::t(ejes));h<-as.double(base::t(home));dd<-as.double(base::t(D));q<-as.double(q);p<-as.double(p)
  nr<-if(op==3L)n else 15L;nc<-if(op==3L)12L else if(op==1L)m else nd
  r<-.C(getNativeSymbolInfo("vmar_cin_diff_bridge",dll)$address,
    op=as.integer(op),n=as.integer(n),marcos=cin_entero(marcos),padres=cin_entero(padres),tipos=cin_entero(tipos),
    ejes=a,ac=length(a),home=h,hc=length(h),q=if(m)q else double(1),qc=m,
    cuerpo=cin_entero(cuerpo),p=if(length(p))p else double(1),pc=length(p),
    dirs=if(length(dd))dd else double(1),dc=length(dd),nd=as.integer(nd),
    salida=double(max(1L,nr*nc)),oc=as.integer(nr*nc),fallo=-1L,geo=0L,estado=0L,NAOK=TRUE)
  if(r$estado!=0L)stop("Estado nativo: ",r$estado,"; cuerpo: ",r$fallo,"; GeoAlgSpa: ",r$geo)
  matrix(r$salida[seq_len(nr*nc)],nr,nc,byrow=TRUE)
}
cin_jacobianos <- function(dll,marcos,padres,tipos,ejes,home,q,cuerpo,p) {
  cin_diff(dll,1L,marcos,padres,tipos,ejes,home,q,cuerpo,p,matrix(numeric(),length(q),0L),0L)
}
cin_tangentes <- function(dll,marcos,padres,tipos,ejes,home,q,cuerpo,p,D) {
  stopifnot(is.matrix(D),ncol(D)>=1L,ncol(D)<=32L)
  cin_diff(dll,2L,marcos,padres,tipos,ejes,home,q,cuerpo,p,D,ncol(D))
}
cin_velocidades <- function(dll,marcos,padres,tipos,ejes,home,q,v) {
  stopifnot(length(v)==length(q))
  cin_diff(dll,3L,marcos,padres,tipos,ejes,home,q,-1L,numeric(),matrix(v,length(q),1L),1L)
}
