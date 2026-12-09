source("bindings/R/native.R")
dll <- cin_abrir(Sys.getenv("CINESTART_LIB"))
print(cin_topologia(dll,c(1,2,3),c(-1,0,1),c(0,1,2)))
print(cin_twist(dll,1,c(0,0,1),0.5))
