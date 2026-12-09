# After the EXT-A R gate, from the repository root:
# Load the checked installation without attaching exported names to the search path.
rlib <- normalizePath("build-mpf4exta/R-lib", mustWork=TRUE)
ns <- loadNamespace("vmar.cinestart", lib.loc=rlib)
stopifnot(as.character(getNamespaceVersion(ns)) == "1.1.0",
          identical(normalizePath(getNamespaceInfo(ns,"path")),
                    normalizePath(file.path(rlib,"vmar.cinestart"))))
I <- as.double(diag(3))
r <- vmar.cinestart::cin_movimiento2(1:3, c(-1L,0L,1L), c(0L,1L,1L),
   rbind(c(0,0,0),c(0,0,1),c(0,0,1)),
   rbind(c(I,0,0,0,1,1),c(I,0,0,0,1,2),c(I,1.5,0,0,2,3)),
   c(0,0), c(1,2), c(0,0))
p <- vmar.cinestart::cin_aceleracion_punto(r$pose[3,],r$velocity[3,],r$acceleration[3,],c(1,0,0))
print(p)
stopifnot(abs(p$acceleration[1]+10.5)<1e-9)
