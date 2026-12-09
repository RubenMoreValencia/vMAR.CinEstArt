local({
  root <- normalizePath(getwd()); stopifnot(file.exists(file.path(root,"CMakeLists.txt")))
  work <- normalizePath(Sys.getenv("CIN_WORK",file.path(root,"build-mpf4b")),mustWork=TRUE)
  prefix <- file.path(work,"prefix"); native <- file.path(work,"evidence")
  gate <- file.path(native,"native-pass.txt")
  if(!file.exists(gate) || !identical(readLines(gate),Sys.getenv("CIN_NATIVE_GATE", "MP-F4-B 0.3.0 NATIVE PASS"))) stop("Primero ejecutar scripts/validar_mpf4b_c23.sh all o native en Terminal/CLion")
  ev <- file.path(root,"evidence",paste0("R-",format(Sys.time(),"%Y%m%d-%H%M%S"))); dir.create(ev,recursive=TRUE)
  run <- function(cmd,args,log) {
    output <- system2(cmd,shQuote(args),stdout=TRUE,stderr=TRUE); writeLines(output,file.path(ev,log)); cat(paste(output,collapse="\n"),"\n")
    status <- attr(output,"status"); if(!is.null(status)&&status!=0) stop(log,": ",status)
    invisible(output)
  }
  old <- setwd(file.path(prefix,"lib")); tryCatch(run("shasum",c("-a","256","-c",file.path(native,"installed.sha256")),"installed-integrity.log"),finally=setwd(old))
  # HF2-R: CMake shared library suffix, not the suffix of R package modules.
  os <- unname(Sys.info()["sysname"])
  ext <- switch(os, Darwin=".dylib", Linux=".so",
                stop("Sistema no contemplado por el gate nativo: ", os))
  lib <- file.path(prefix,"lib",paste0("libvmar_cinestart",ext))
  if (!file.exists(lib)) stop("Biblioteca CMake instalada no localizada: ",lib,
                             "; R dynlib.ext=",.Platform$dynlib.ext)
  cat("HF2-R | CMake library:",lib,"\n")
  cat("HF2-R | R dynlib.ext:",.Platform$dynlib.ext,"\n")
  writeLines(c("MP-F4-B 0.3.0 regression A",paste("OS:",os),
               paste("R dynlib.ext:",.Platform$dynlib.ext),paste("CMake library:",lib)),
             file.path(ev,"runner-info.log"))
  source(file.path(root,"bindings/R/native.R"),local=TRUE); dll <- cin_abrir(lib)
  r <- cin_topologia(dll,c(4,1,3,7),c(2,-1,1,1),c(1,0,2,0)); stopifnot(identical(r$orden,c(1L,2L,3L,0L)),r$nq==2L,r$nv==2L)
  h <- c(0,-1,0,1,0,0,0,0,1,1,2,3); rows <- list()
  for(q in seq(-3,3,length.out=61)) {
    for(k in 1:2) {
      r <- cin_pose(dll,k,c(1,0,0),q,h,c(1,2)); expected <- if(k==1) c(0,-cos(q),sin(q),1,0,0,0,sin(q),cos(q),1,2,3) else c(h[1:9],1,2+q,3)
      actual <- c(as.double(t(r$R)),r$t); err <- abs(actual-expected); rows[[length(rows)+1L]] <- data.frame(q=q,tipo=k,componente=seq_along(err),actual=actual,referencia=expected,error=err,pass=err<=1e-12)
    }
  }
  tabla <- do.call(rbind,rows); utils::write.csv(tabla,file.path(ev,"R.csv"),row.names=FALSE); stopifnot(all(tabla$pass)); cat("R independent pose oracle:",sum(tabla$pass),"/",nrow(tabla),"PASS\nEvidence:",ev,"\n")
})
