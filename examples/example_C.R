# Ejecutar desde la raíz del proyecto, tras NATIVE PASS.
source("bindings/R/native.R",encoding="UTF-8")
lib<-file.path("build-mpf4c","prefix","lib",paste0("libvmar_cinestart",switch(unname(Sys.info()["sysname"]),Darwin=".dylib",Linux=".so",stop("OS"))))
dll<-cin_abrir(lib);I<-as.double(t(diag(3)));f<-c(10L,20L,30L);pa<-c(-1L,0L,1L);k<-c(0L,1L,1L);a<-rbind(c(0,0,0),c(0,0,1),c(0,0,1));h<-rbind(c(I,0,0,0,10,10),c(I,0,0,0,10,20),c(I,1.5,0,0,20,30));q<-c(.4,.65);v<-c(.5,-.3);pt<-c(1,0,0)
J<-cin_jacobianos(dll,f,pa,k,a,h,q,2L,pt);print(list(Jp=J[1:3,],Jb=J[4:9,],Js=J[10:15,]));print(cin_tangentes(dll,f,pa,k,a,h,q,2L,pt,cbind(v,c(1,0))));print(cin_velocidades(dll,f,pa,k,a,h,q,v))
