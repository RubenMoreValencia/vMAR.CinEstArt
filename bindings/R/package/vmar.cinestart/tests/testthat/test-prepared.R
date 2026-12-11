test_that("prepared motion and simultaneous point tasks match scalar calls", {
 I<-as.double(diag(3)); f<-1:3; par<-c(-1L,0L,1L); k<-c(0L,1L,1L)
 ax<-rbind(c(0,0,0),c(0,0,1),c(0,0,1))
 h<-rbind(c(I,0,0,0,1,1),c(I,0,0,0,1,2),c(I,1.5,0,0,2,3))
 q<-c(0,0); v<-c(1,2); a<-c(.4,-.7)
 ref<-cin_movimiento2(f,par,k,ax,h,q,v,a)
 model<-cin_preparar_modelo(f,par,k,ax,h)
 got<-cin_movimiento2_preparado(model,q,v,a)
 expect_equal(got,ref,tolerance=1e-11)
 points<-rbind(c(1,0,0),c(0,1,0),c(.25,0,0)); bodies<-c(2L,2L,1L)
 batch<-cin_tareas2_preparadas(model,q,v,a,bodies,points)
 for(i in seq_len(nrow(points))) {
   j<-bodies[i]+1L
   scalar<-cin_aceleracion_punto(ref$pose[j,],ref$velocity[j,],ref$acceleration[j,],points[i,])
   bias<-cin_aceleracion_punto(ref$pose[j,],ref$velocity[j,],ref$bias[j,],points[i,])
   expect_equal(batch$velocity[i,],scalar$velocity,tolerance=1e-11)
   expect_equal(batch$acceleration[i,],scalar$acceleration,tolerance=1e-11)
   expect_equal(batch$bias[i,],bias$acceleration,tolerance=1e-11)
 }
})

test_that("prepared zero-coordinate model and bad task are handled", {
 I<-as.double(diag(3)); model<-cin_preparar_modelo(1L,-1L,0L,matrix(0,1,3),matrix(c(I,0,0,0,1,1),1,14))
 expect_equal(dim(cin_movimiento2_preparado(model,numeric(),numeric(),numeric())$pose),c(1L,14L))
 expect_error(cin_tareas2_preparadas(model,numeric(),numeric(),numeric(),2L,matrix(c(0,0,0),1,3)),"CinEstArt")
})
