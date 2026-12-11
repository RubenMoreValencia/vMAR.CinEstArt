#' Propagacion cinematica de segundo orden
#' @param marcos Identificadores positivos de marco.
#' @param padres Indices base cero, -1 para raiz.
#' @param tipos 0 fijo, 1 revoluta, 2 prismatica.
#' @param ejes Matriz n por 3, ejes locales unitarios o nulos para fijas.
#' @param home Matriz n por 14, R por filas, t, destino, origen.
#' @param q,v,a Coordenadas, velocidades y aceleraciones escalares en orden de entrada.
#' @return Lista con pose (n por 14), velocity, acceleration y bias (n por 6).
#'   Los ultimos tres campos usan coordenadas corporales angular-lineal.
#' @export
cin_movimiento2 <- function(marcos,padres,tipos,ejes,home,q,v,a) {
 n <- length(marcos); nq <- length(q)
 stopifnot(n>=1L,n<=256L,nq<=255L,length(padres)==n,length(tipos)==n,
           identical(dim(ejes),c(n,3L)),identical(dim(home),c(n,14L)),length(v)==nq,length(a)==nq)
 nz <- function(x) if(length(x)) as.double(x) else double(1)
 r <- .C(C_vmar_cin_motion2_bridge,n=as.integer(n),marcos=cin_entero(marcos),padres=cin_entero(padres),tipos=cin_entero(tipos),
         axes=as.double(t(ejes)),ac=as.integer(3*n),home=as.double(t(home)),hc=as.integer(14*n),q=nz(q),qc=as.integer(nq),
         v=nz(v),vc=as.integer(nq),a=nz(a),alc=as.integer(nq),out=double(32*n),oc=as.integer(32*n),body=-1L,geo=0L,na=0L,status=0L,NAOK=TRUE)
 if(r$status!=0L) stop("CinEstArt ",r$status,"; body ",r$body,"; GeoAlgSpa ",r$geo,"; NumAlg ",r$na)
 z <- matrix(r$out,n,32L,byrow=TRUE)
 list(pose=z[,1:14,drop=FALSE],velocity=z[,15:20,drop=FALSE],acceleration=z[,21:26,drop=FALSE],bias=z[,27:32,drop=FALSE])
}
#' Velocidad y aceleracion cartesiana de un punto fijo
#' @param pose Pose plana de 14 elementos.
#' @param v Twist corporal de seis elementos.
#' @param a Derivada del twist corporal, o sesgo para aceleracion de sesgo.
#' @param p Punto fijo local de tres elementos.
#' @return Lista velocity y acceleration en el marco mundial.
#' @export
cin_aceleracion_punto <- function(pose,v,a,p) {
 stopifnot(length(pose)==14L,length(v)==6L,length(a)==6L,length(p)==3L)
 r <- .C(C_vmar_cin_point_acceleration_bridge,as.double(pose),as.double(v),as.double(a),as.double(p),out=double(6),geo=0L,na=0L,status=0L,NAOK=TRUE)
 if(r$status!=0L) stop("CinEstArt ",r$status,"; GeoAlgSpa ",r$geo,"; NumAlg ",r$na)
 list(velocity=r$out[1:3],acceleration=r$out[4:6])
}
#' Preparar un modelo cinemático inmutable
#'
#' Copia la topología, los ejes y las poses locales. La evaluación reutiliza
#' esa preparación sin reconstruir la topología en cada estado.
#' @param marcos Identificadores positivos de marco.
#' @param padres Índices base cero; -1 identifica la raíz.
#' @param tipos 0 fijo, 1 revoluta, 2 prismática.
#' @param ejes Matriz n por 3.
#' @param home Matriz n por 14: R9, t3, destino, origen.
#' @return Puntero externo con finalizador; liberación automática al recolectar.
#' @export
cin_preparar_modelo <- function(marcos,padres,tipos,ejes,home) {
 n <- length(marcos)
 stopifnot(n>=1L,n<=256L,length(padres)==n,length(tipos)==n,
           identical(dim(ejes),c(n,3L)),identical(dim(home),c(n,14L)))
 .Call(C_cin_prepared_create_call,cin_entero(marcos),cin_entero(padres),cin_entero(tipos),
       as.double(t(ejes)),as.double(t(home)))
}
#' Evaluar segundo orden sobre un modelo preparado
#' @param modelo Resultado de `cin_preparar_modelo`.
#' @param q,v,a Coordenadas, velocidades y aceleraciones escalares.
#' @return Pose, twist corporal, derivada del twist y sesgo por cuerpo.
#' @export
cin_movimiento2_preparado <- function(modelo,q,v,a) {
 stopifnot(inherits(modelo,"vmar_cin_prepared_model"),length(q)==length(v),length(q)==length(a))
 .Call(C_cin_motion2_prepared_call,modelo,as.double(q),as.double(v),as.double(a))
}
#' Evaluar tareas de puntos simultáneas con el modelo preparado
#' @param modelo Resultado de `cin_preparar_modelo`.
#' @param q,v,a Coordenadas, velocidades y aceleraciones escalares.
#' @param cuerpos Índices base cero de los cuerpos para cada tarea.
#' @param puntos Matriz nt por 3 de puntos locales fijos.
#' @return Posición, velocidad, aceleración y sesgo cartesianos por tarea.
#' @export
cin_tareas2_preparadas <- function(modelo,q,v,a,cuerpos,puntos) {
 nt <- length(cuerpos)
 stopifnot(inherits(modelo,"vmar_cin_prepared_model"),length(q)==length(v),length(q)==length(a),
           nt<=256L,identical(dim(puntos),c(nt,3L)))
 .Call(C_cin_tasks2_prepared_call,modelo,as.double(q),as.double(v),as.double(a),
       cin_entero(cuerpos),as.double(t(puntos)))
}
