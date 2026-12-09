source("bindings/R/native.R");source("bindings/R/diagnostic.R")
dll<-cin_abrir(Sys.getenv("CINESTART_LIB"));q<-.001
J<-rbind(c(-sin(q),-sin(q)),c(1.5+cos(q),cos(q)))
d<-cin_diagnostico(dll,J,c(1,1),c(1,1),2,c(1,0),c(1,0),lambda=.03)
print(d[c("rank","classification","sigma","task_condition","pinv","damped","task_action","null_action")])
