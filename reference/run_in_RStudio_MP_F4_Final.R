local({
 root <- normalizePath(getwd(), mustWork=TRUE)
 work <- normalizePath(Sys.getenv("CIN_WORK", file.path(root,"build-mpf4final")), mustWork=TRUE)
 ev <- file.path(work,"evidence"); prefix <- file.path(work,"prefix")
 gate <- "MP-F4-Final 1.0.0 NATIVE PASS"
 stopifnot(identical(readLines(file.path(ev,"native-pass.txt")), gate))
 unlink(file.path(ev,"R-final-pass.txt"))
 old <- Sys.getenv(c("CIN_WORK","CIN_NATIVE_GATE","VMAR_CINESTART_PREFIX"),unset=NA_character_)
 restore_env <- function() { for(i in seq_along(old)) if(is.na(old[i])) Sys.unsetenv(names(old)[i]) else do.call(Sys.setenv,stats::setNames(list(old[i]),names(old)[i])) }
 Sys.setenv(CIN_WORK=work,CIN_NATIVE_GATE=gate,VMAR_CINESTART_PREFIX=prefix)
 tryCatch({
  # Historical independent oracles in an isolated environment; no GlobalEnv lookup.
  source(file.path(root,"reference/run_in_RStudio_MP_F4_E.R"),local=new.env(parent=baseenv()),encoding="UTF-8")
  if(!requireNamespace("roxygen2",quietly=TRUE)||!requireNamespace("testthat",quietly=TRUE)) stop("Instalar roxygen2 y testthat antes de continuar")
  stage <- file.path(work,"R-source"); unlink(stage,recursive=TRUE); dir.create(stage,recursive=TRUE)
  src <- file.path(root,"bindings/R/package/vmar.cinestart")
  stopifnot(file.copy(src,stage,recursive=TRUE)); pkg <- file.path(stage,"vmar.cinestart")
  run <- function(cmd,args,log,wd=work) {
   prev <- setwd(wd); on.exit(setwd(prev),add=TRUE)
   output <- system2(cmd,shQuote(args),stdout=TRUE,stderr=TRUE)
   writeLines(output,file.path(ev,log)); cat(paste(output,collapse="\n"),"\n")
   status <- attr(output,"status"); if(!is.null(status)&&status!=0L) stop(log,": ",status)
   invisible(output)
  }
  # HF1: keep bootstrap NAMESPACE; generate Makevars before pkgload/roxygen2.
  run("sh","configure","R-configure.log",pkg)
  run(file.path(R.home("bin"),"Rscript"),c("--vanilla","-e","roxygen2::roxygenise('.', roclets=c('rd','namespace'))"),"R-roxygen.log",pkg)
  unlink(list.files(file.path(pkg,"src"),pattern="\\.(o|so|dylib|dll)$",full.names=TRUE))
  # Build and check the generated source, not the raw adapters.
  run(file.path(R.home("bin"),"R"),c("CMD","build","--no-build-vignettes",pkg),"R-build.log")
  tar <- file.path(work,"vmar.cinestart_1.0.0.tar.gz"); stopifnot(file.exists(tar))
  run(file.path(R.home("bin"),"R"),c("CMD","check","--no-manual","--no-build-vignettes",tar),"R-check.log")
  check <- readLines(file.path(work,"vmar.cinestart.Rcheck","00check.log"))
  if(any(grepl("Status:.*(ERROR|WARNING)",check))) stop("R CMD check requiere corrección")
  if(any(grepl("Status:.*NOTE",check))) stop("R CMD check presenta NOTE; revisar antes de certificar: ",file.path(work,"vmar.cinestart.Rcheck","00check.log"))
  stopifnot(any(grepl("Status: OK",check,fixed=TRUE)))
  # R CMD check installs and tests the package. Store its source archive hash.
  run("shasum",c("-a","256",tar),"R-package-sha256.log")
  stopifnot(file.copy(file.path(ev,"installed.sha256"),file.path(ev,"R-installed.sha256"),overwrite=TRUE))
  writeLines("MP-F4-Final 1.0.0 R PASS",file.path(ev,"R-final-pass.txt"))
  cat("MP-F4-Final 1.0.0 R PASS\n", "Documentación generada en: ",pkg,"\n",sep="")
 }, finally=restore_env())
}, envir=new.env(parent=baseenv()))
