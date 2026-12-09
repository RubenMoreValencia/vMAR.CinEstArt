source("bindings/R/native.R",encoding="UTF-8")
dll <- cin_abrir(Sys.getenv("CINESTART_LIB"))
I <- as.double(t(diag(3)))
poses <- cin_fk(dll,1:3,c(-1,0,1),c(0,1,1),rbind(c(0,0,0),c(0,0,1),c(0,0,1)),
                rbind(c(I,0,0,0,1,1),c(I,0,0,0,1,2),c(I,1.5,0,0,2,3)),c(.4,.5))
print(cin_punto(dll,poses[3,],c(1,0,0)))
print(c(1.5*cos(.4)+cos(.9),1.5*sin(.4)+sin(.9),0))
