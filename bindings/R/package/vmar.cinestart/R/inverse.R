# Direct native IK adapter. No fallback; status separate from convergence.
#' Construye el vector de 14 parámetros del solver inverso.
#'
#' Interfaz registrada al motor C23 instalado; sin sustitución matemática.
#' @param rango_esperado Rango esperado declarado, no inferido.
#' @param estrategia 0 pseudoinversa, 1 Tikhonov fijo, 2 contextual.
#' @param max_iter Máximo de pasos aceptados, de 1 a 1000.
#' @param max_backtracks Máximo de retrocesos, de 1 a 30.
#' @param atol Tolerancia absoluta de rango.
#' @param rtol Tolerancia relativa de rango.
#' @param cerca Umbral de proximidad a singularidad.
#' @param lambda_min Regularización mínima positiva.
#' @param lambda_max Regularización máxima.
#' @param tol_residual Tolerancia de la norma del residual normalizado.
#' @param tol_paso Tolerancia de paso normalizado.
#' @param paso_max Radio máximo del paso normalizado.
#' @param beta_postura Peso de objetivo secundario.
#' @param paso_escape Radio de exploración, cero desactiva.
#' @return Construye el vector de 14 parámetros del solver inverso.
#' @export
cin_config_inversa <- function(rango_esperado,estrategia=2L,max_iter=150L,max_backtracks=20L,atol=1e-12,rtol=1e-10,cerca=1e-3,lambda_min=.001,lambda_max=.1,tol_residual=1e-9,tol_paso=1e-13,paso_max=.5,beta_postura=0,paso_escape=.3) {
  c(estrategia,max_iter,max_backtracks,rango_esperado,atol,rtol,cerca,lambda_min,lambda_max,tol_residual,tol_paso,paso_max,beta_postura,paso_escape)
}
#' Resuelve una tarea de posición y/o orientación; lista con estado, configuración, residual y traza.
#'
#' Interfaz registrada al motor C23 instalado; sin sustitución matemática.
#' @param marcos Identificadores de marco positivos; en cin_pose, par destino/origen.
#' @param padres Índices de padres base cero; -1 para raíz.
#' @param tipos Tipos 0 fijo, 1 revoluta, 2 prismática.
#' @param ejes Matriz n por 3 de ejes locales.
#' @param home Pose inicial; cin_pose recibe 12 doubles R por filas y t; las demás, matriz n por 14 (R por filas, t, destino, origen).
#' @param cuerpo Índice base cero del cuerpo seleccionado.
#' @param mascara Bits 1, 2, 4 para posición x, y, z; 8 para orientación SO(3).
#' @param p Punto local de tres componentes.
#' @param objetivo Punto objetivo en marco mundial.
#' @param R_objetivo Matriz de rotación objetivo 3 por 3.
#' @param q0 Configuración inicial factible.
#' @param inferior Límites inferiores finitos.
#' @param superior Límites superiores finitos.
#' @param escala_tarea Factores positivos de normalización de las filas.
#' @param escala_articular Escalas positivas de coordenadas articulares.
#' @param postura Postura de referencia del objetivo secundario.
#' @param cfg Vector de 14 parámetros generado por cin_config_inversa.
#' @return Resuelve una tarea de posición y/o orientación; lista con estado, configuración, residual y traza.
#' @export
cin_inversa <- function(marcos,padres,tipos,ejes,home,cuerpo,mascara,p,objetivo,R_objetivo=diag(3),q0,inferior,superior,escala_tarea,escala_articular,postura=q0,cfg) {
  n<-length(marcos);nq<-length(q0);m<-length(escala_tarea);stopifnot(n>=1L,n<=256L,nq<=255L,m>=1L,m<=6L,length(padres)==n,length(tipos)==n,identical(dim(ejes),c(n,3L)),identical(dim(home),c(n,14L)),length(cuerpo)==1L,length(mascara)==1L,length(p)==3L,length(objetivo)==3L,identical(dim(R_objetivo),c(3L,3L)),all(lengths(list(inferior,superior,escala_articular,postura))==nq),length(cfg)==14L,all(is.finite(cfg)),cfg[2]==trunc(cfg[2]),cfg[2]>=1,cfg[2]<=1000)
  mascara<-cin_entero(mascara);stopifnot(mascara>=1L,mascara<=15L,m==sum(bitwAnd(mascara,c(1L,2L,4L))!=0L)+3L*as.integer(bitwAnd(mascara,8L)!=0L))
  a<-as.double(t(ejes));h<-as.double(t(home));task<-as.double(c(p,objetivo,t(R_objetivo)));param<-as.double(c(q0,inferior,superior,escala_articular,postura));cap<-as.integer(12L+nq+m+(cfg[2]+1)*8)
  r<-.C(C_vmar_cin_ik_bridge,n=as.integer(n),marcos=cin_entero(marcos),padres=cin_entero(padres),tipos=cin_entero(tipos),axes=a,ac=length(a),home=h,hc=length(h),target=cin_entero(cuerpo),mask=mascara,task=task,tc=15L,params=if(nq)param else double(1),pc=as.integer(5*nq),qc=as.integer(nq),ts=as.double(escala_tarea),m=as.integer(m),cfg=as.double(cfg),cc=14L,out=double(cap),oc=cap,body=-1L,geo=0L,numalg=0L,status=0L,NAOK=TRUE)
  if(r$status!=0L)stop("CinEstArt ",r$status,"; cuerpo ",r$body,"; GeoAlgSpa ",r$geo,"; NumAlg ",r$numalg)
  keys<-c("termination","iterations","evaluations","initial_norm","final_norm","rank","classification","sigma_max","retained_min","lambda_final","escapes","path_length");res<-as.list(setNames(r$out[1:12],keys));res$reason<-c("reached","stalled","iteration_limit")[res$termination+1L];res$q<-r$out[12L+seq_len(nq)];res$residual<-r$out[12L+nq+seq_len(m)];res$trace<-as.data.frame(matrix(r$out[12L+nq+m+seq_len(8L*(res$iterations+1L))],ncol=8L,byrow=TRUE));names(res$trace)<-c("iteration","norm","step","rank","classification","lambda","kind","evaluations");res
}
