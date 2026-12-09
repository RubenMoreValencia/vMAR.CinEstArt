# Direct native consumer, not an installed R package. No mathematical fallback.
cin_entero <- function(x) {
  if (!is.numeric(x) || any(!is.finite(x) | x != trunc(x) | abs(x) > .Machine$integer.max)) stop("Enteros inv\u00e1lidos")
  as.integer(x)
}
#' Valida el árbol y devuelve orden topológico, offsets, raíz, nq y nv.
#'
#' Interfaz registrada al motor C23 instalado; sin sustitución matemática.
#' @param marcos Identificadores de marco positivos; en cin_pose, par destino/origen.
#' @param padres Índices de padres base cero; -1 para raíz.
#' @param tipos Tipos 0 fijo, 1 revoluta, 2 prismática.
#' @return Valida el árbol y devuelve orden topológico, offsets, raíz, nq y nv.
#' @export
cin_topologia <- function(marcos, padres, tipos) {
  n <- length(marcos)
  stopifnot(n>=1L,n<=256L,length(padres)==n,length(tipos)==n)
  r <- .C(C_vmar_cin_topology_bridge, n=as.integer(n), marcos=cin_entero(marcos), padres=cin_entero(padres), tipos=cin_entero(tipos), orden=integer(n), offsets=integer(n), capacidad=as.integer(n), meta=integer(3), estado=0L)
  if(r$estado!=0L) stop("Estado nativo: ",r$estado)
  list(orden=r$orden, offsets=r$offsets, raiz=r$meta[1], nq=r$meta[2], nv=r$meta[3])
}
#' Calcula el twist articular angular-lineal.
#'
#' Interfaz registrada al motor C23 instalado; sin sustitución matemática.
#' @param tipo Tipo articular: 0, 1 o 2.
#' @param eje Eje de tres componentes en marco hijo; unitario si móvil.
#' @param q Coordenadas en radianes o metros, según tipo y orden de entrada.
#' @return Calcula el twist articular angular-lineal.
#' @export
#' @examples
#' cin_twist(1L, c(0, 0, 1), 0.5)
cin_twist <- function(tipo,eje,q) {
  stopifnot(length(tipo)==1,length(eje)==3,length(q)==1)
  r <- .C(C_vmar_cin_twist_bridge, tipo=cin_entero(tipo), eje=as.double(eje), q=as.double(q), salida=double(6), estado=0L, NAOK=TRUE)
  if(r$estado!=0L) stop("Estado nativo: ",r$estado)
  r$salida
}
#' Calcula la pose relativa articular; devuelve R, t y marcos.
#'
#' Interfaz registrada al motor C23 instalado; sin sustitución matemática.
#' @param tipo Tipo articular: 0, 1 o 2.
#' @param eje Eje de tres componentes en marco hijo; unitario si móvil.
#' @param q Coordenadas en radianes o metros, según tipo y orden de entrada.
#' @param home Pose inicial; cin_pose recibe 12 doubles R por filas y t; las demás, matriz n por 14 (R por filas, t, destino, origen).
#' @param marcos Identificadores de marco positivos; en cin_pose, par destino/origen.
#' @return Calcula la pose relativa articular; devuelve R, t y marcos.
#' @export
cin_pose <- function(tipo,eje,q,home,marcos) {
  stopifnot(length(tipo)==1,length(eje)==3,length(q)==1,length(home)==12,length(marcos)==2)
  r <- .C(C_vmar_cin_pose_bridge, tipo=cin_entero(tipo), eje=as.double(eje), q=as.double(q), home=as.double(home), marcos=cin_entero(marcos), salida=double(12), estado=0L, geo=0L, NAOK=TRUE)
  if(r$estado!=0L) stop("Estado nativo: ",r$estado,"; GeoAlgSpa: ",r$geo)
  list(R=matrix(r$salida[1:9],3,3,byrow=TRUE),t=r$salida[10:12],marcos=marcos)
}
# FK arrays as rows by body (home n x 14, axes n x 3). q ordered by input.
#' Evalúa poses absolutas en el orden de entrada; retorna matriz n por 14.
#'
#' Interfaz registrada al motor C23 instalado; sin sustitución matemática.
#' @param marcos Identificadores de marco positivos; en cin_pose, par destino/origen.
#' @param padres Índices de padres base cero; -1 para raíz.
#' @param tipos Tipos 0 fijo, 1 revoluta, 2 prismática.
#' @param ejes Matriz n por 3 de ejes locales.
#' @param home Pose inicial; cin_pose recibe 12 doubles R por filas y t; las demás, matriz n por 14 (R por filas, t, destino, origen).
#' @param q Coordenadas en radianes o metros, según tipo y orden de entrada.
#' @return Evalúa poses absolutas en el orden de entrada; retorna matriz n por 14.
#' @export
cin_fk <- function(marcos, padres, tipos, ejes, home, q) {
  n <- length(marcos); stopifnot(n>=1L,n<=256L,length(padres)==n,length(tipos)==n,
    is.matrix(ejes),identical(dim(ejes),c(n,3L)),is.matrix(home),identical(dim(home),c(n,14L)))
  a <- as.double(t(ejes)); h <- as.double(t(home)); q <- as.double(q)
  r <- .C(C_vmar_cin_fk_bridge,n=as.integer(n),marcos=cin_entero(marcos),padres=cin_entero(padres),tipos=cin_entero(tipos),ejes=a,ac=length(a),home=h,hc=length(h),q=if(length(q)) q else double(1),qc=length(q),salida=double(14*n),oc=as.integer(14*n),cuerpo=-1L,geo=0L,estado=0L,NAOK=TRUE)
  if(r$estado!=0L) stop("Estado nativo: ",r$estado,"; cuerpo: ",r$cuerpo,"; GeoAlgSpa: ",r$geo)
  matrix(r$salida,nrow=n,byrow=TRUE)
}
#' Calcula la transformación relativa entre dos poses absolutas.
#'
#' Interfaz registrada al motor C23 instalado; sin sustitución matemática.
#' @param a Pose absoluta de 14 componentes del primer cuerpo.
#' @param b Pose absoluta de 14 componentes del segundo cuerpo.
#' @return Calcula la transformación relativa entre dos poses absolutas.
#' @export
cin_relativa <- function(a,b) {
  stopifnot(length(a)==14L,length(b)==14L)
  r <- .C(C_vmar_cin_relative_bridge,as.double(a),as.double(b),salida=double(14),estado=0L,geo=0L,NAOK=TRUE)
  if(r$estado!=0L) stop("Estado nativo: ",r$estado,"; GeoAlgSpa: ",r$geo)
  r$salida
}
#' Transforma un punto local a su marco destino.
#'
#' Interfaz registrada al motor C23 instalado; sin sustitución matemática.
#' @param pose Pose de 14 componentes (R por filas, t, destino, origen).
#' @param p Punto local de tres componentes.
#' @return Transforma un punto local a su marco destino.
#' @export
cin_punto <- function(pose,p) {
  stopifnot(length(pose)==14L,length(p)==3L)
  r <- .C(C_vmar_cin_point_bridge,as.double(pose),as.double(p),salida=double(3),estado=0L,geo=0L,NAOK=TRUE)
  if(r$estado!=0L) stop("Estado nativo: ",r$estado,"; GeoAlgSpa: ",r$geo)
  r$salida
}
# C: point (3 rows), body (6), spatial (6); twist order angular-linear.
cin_diff <- function(op,marcos,padres,tipos,ejes,home,q,cuerpo,p,D,nd) {
  n<-length(marcos);m<-length(q)
  stopifnot(n>=1L,n<=256L,m<256L,length(padres)==n,length(tipos)==n,
    is.matrix(ejes),identical(dim(ejes),c(n,3L)),is.matrix(home),identical(dim(home),c(n,14L)),
    length(cuerpo)==1L,length(p)==(if(op==3L)0L else 3L),
    nd>=0L,nd<=32L,is.matrix(D),identical(dim(D),c(m,nd)))
  a<-as.double(base::t(ejes));h<-as.double(base::t(home));dd<-as.double(base::t(D));q<-as.double(q);p<-as.double(p)
  nr<-if(op==3L)n else 15L;nc<-if(op==3L)12L else if(op==1L)m else nd
  r<-.C(C_vmar_cin_diff_bridge,
    op=as.integer(op),n=as.integer(n),marcos=cin_entero(marcos),padres=cin_entero(padres),tipos=cin_entero(tipos),
    ejes=a,ac=length(a),home=h,hc=length(h),q=if(m)q else double(1),qc=m,
    cuerpo=cin_entero(cuerpo),p=if(length(p))p else double(1),pc=length(p),
    dirs=if(length(dd))dd else double(1),dc=length(dd),nd=as.integer(nd),
    salida=double(max(1L,nr*nc)),oc=as.integer(nr*nc),fallo=-1L,geo=0L,estado=0L,NAOK=TRUE)
  if(r$estado!=0L)stop("Estado nativo: ",r$estado,"; cuerpo: ",r$fallo,"; GeoAlgSpa: ",r$geo)
  matrix(r$salida[seq_len(nr*nc)],nr,nc,byrow=TRUE)
}
#' Devuelve matriz de 15 filas: punto, twist corporal y twist espacial.
#'
#' Interfaz registrada al motor C23 instalado; sin sustitución matemática.
#' @param marcos Identificadores de marco positivos; en cin_pose, par destino/origen.
#' @param padres Índices de padres base cero; -1 para raíz.
#' @param tipos Tipos 0 fijo, 1 revoluta, 2 prismática.
#' @param ejes Matriz n por 3 de ejes locales.
#' @param home Pose inicial; cin_pose recibe 12 doubles R por filas y t; las demás, matriz n por 14 (R por filas, t, destino, origen).
#' @param q Coordenadas en radianes o metros, según tipo y orden de entrada.
#' @param cuerpo Índice base cero del cuerpo seleccionado.
#' @param p Punto local de tres componentes.
#' @return Devuelve matriz de 15 filas: punto, twist corporal y twist espacial.
#' @export
cin_jacobianos <- function(marcos,padres,tipos,ejes,home,q,cuerpo,p) {
  cin_diff(1L,marcos,padres,tipos,ejes,home,q,cuerpo,p,matrix(numeric(),length(q),0L),0L)
}
#' Multiplica los Jacobianos por direcciones generalizadas.
#'
#' Interfaz registrada al motor C23 instalado; sin sustitución matemática.
#' @param marcos Identificadores de marco positivos; en cin_pose, par destino/origen.
#' @param padres Índices de padres base cero; -1 para raíz.
#' @param tipos Tipos 0 fijo, 1 revoluta, 2 prismática.
#' @param ejes Matriz n por 3 de ejes locales.
#' @param home Pose inicial; cin_pose recibe 12 doubles R por filas y t; las demás, matriz n por 14 (R por filas, t, destino, origen).
#' @param q Coordenadas en radianes o metros, según tipo y orden de entrada.
#' @param cuerpo Índice base cero del cuerpo seleccionado.
#' @param p Punto local de tres componentes.
#' @param D Matriz nq por k de direcciones, k entre 1 y 32.
#' @return Multiplica los Jacobianos por direcciones generalizadas.
#' @export
cin_tangentes <- function(marcos,padres,tipos,ejes,home,q,cuerpo,p,D) {
  stopifnot(is.matrix(D),ncol(D)>=1L,ncol(D)<=32L)
  cin_diff(2L,marcos,padres,tipos,ejes,home,q,cuerpo,p,D,ncol(D))
}
#' Propaga velocidades; matriz n por 12, twist corporal y espacial.
#'
#' Interfaz registrada al motor C23 instalado; sin sustitución matemática.
#' @param marcos Identificadores de marco positivos; en cin_pose, par destino/origen.
#' @param padres Índices de padres base cero; -1 para raíz.
#' @param tipos Tipos 0 fijo, 1 revoluta, 2 prismática.
#' @param ejes Matriz n por 3 de ejes locales.
#' @param home Pose inicial; cin_pose recibe 12 doubles R por filas y t; las demás, matriz n por 14 (R por filas, t, destino, origen).
#' @param q Coordenadas en radianes o metros, según tipo y orden de entrada.
#' @param v Velocidades articulares; nv=nq en este perfil.
#' @return Propaga velocidades; matriz n por 12, twist corporal y espacial.
#' @export
cin_velocidades <- function(marcos,padres,tipos,ejes,home,q,v) {
  stopifnot(length(v)==length(q))
  cin_diff(3L,marcos,padres,tipos,ejes,home,q,-1L,numeric(),matrix(v,length(q),1L),1L)
}
