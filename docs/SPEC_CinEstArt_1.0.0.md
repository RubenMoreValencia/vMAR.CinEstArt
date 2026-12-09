# Especificación científica consolidada — vMAR.CinEstArt 1.0.0
**Autor:** Rubén Alexander More Valencia. Filosofía DSNeuralRNAS, Fase 4. Candidato de distribución; base matemática 0.6.0 validada en macOS. Este documento integra los contratos locales A–E, no sustituye los originales SPEC-04–06 y D04 aún no recuperados.

## Ontología, finalidad y dominio
Cuerpo: elemento geométrico identificado por marco positivo; articulación: relación local padre–hijo; árbol: un único nodo raíz fijo y caminos ancestrales acíclicos. Configuración q: una coordenada por articulación revoluta o prismática; las fijas no tienen coordenadas. Capacidad de 1–256 cuerpos, 0–255 coordenadas, tareas de 1–6 componentes y 1–32 direcciones tangentes. Raíz fija respecto a W, que puede ser externo. Sin fuerzas, masas, dinámica, colisiones, restricciones de lazo, planificación global, base móvil ni articulaciones no escalares. n_q=n_v en este perfil; no se certifica el requisito general n_q≠n_v. No extrapolar a cuaterniones como coordenadas independientes.

## A. Convenciones y modelo
T_AB transforma coordenadas B a A; rotaciones activas diestras, vectores columna, matrices row-major en C, unidades SI, radianes. H_i=T_{p(i),i}(0), T_i(q)=H_i Exp(S_i q_i). S=[a;0] revoluta alrededor del origen hijo o [0;a] prismática, eje unitario local. Ejes fijos nulos. Orden de q según entrada de articulaciones no fijas, no orden topológico. Root parent SIZE_MAX tipado / -1 transporte. A reutiliza norma y escala de NumAlg y Exp/compose de GeoAlgSpa. Ver SPEC_MP_F4_A.md.

## B. Configuración
T_Wi=T_W,parent T_i en recorrido padre antes que hijo. T_AB=T_WA^-1 T_WB; punto y=R p+t. La composición por aristas evita limitar el árbol al tamaño de la API de cadenas GeoAlgSpa. No se duplica SE(3). Ver SPEC_MP_F4_B.md.

## C. Diferenciación
V_b^=T^-1 dT/dt; V_s^=(dT/dt)T^-1. Twist angular-lineal. J_b[:,j]=Ad(T_Wi^-1 T_Wj) S_j, J_s[:,j]=Ad(T_Wj) S_j para j ancestral; otras columnas exactamente nulas. J_p=G_R J_b, G_R=[-R[p]_x,R] vía GeoAlgSpa/NumAlg AD. Punto local constante; si p depende de q, falta R dp/dq. Generalización J_v=J_q N(q) requiere contrato adicional; aquí N=I. Tangentes J D y velocidades recursivas de todos los cuerpos. Ver SPEC_MP_F4_C.md.

## D. Interpretación espectral
A=W_t J S_q con escalas positivas declaradas; no comparar directamente magnitudes lineales/angulares. SVD económica NumAlg. tau=max(atol,rtol*sigma_max), rango número de valores estrictamente mayores; rango esperado hipótesis del consumidor. Clase 0 regular, 1 próxima, 2 déficit respecto a expectativa, 3 excede expectativa. Déficit tarea m-r, nulidad n-r. Condición de tarea infinita si r<m; condición retenida de espectro truncado. U y Vt no se comparan por signo ni base particular ante valores repetidos. P_t=U_r U_r^T; acción P_n z=z-V_r V_r^T z; no se materializa P_n. Pseudoinversa truncada, Tikhonov con todos los valores; lambda explícita positiva. Ver SPEC_MP_F4_D.md.

## E. Búsqueda local
Residual de posición p_d-p y de orientación e_R=Log(R^T R_d) en marco corporal. J_e=-de/dq; para orientación Jl(e_R)^-1 J_b,angular. SO(3) log principal no diferenciable globalmente en pi. Se usa W_t e y A=W_t J_e S_q. Paso z=A+ W_t e o A_lambda+ W_t e + término secundario proyectado. Proyección sobre caja, radio normalizado y retroceso, aceptación por disminución estricta del residual real. Si no mejora, gradiente proyectado y exploración determinista. Contextual lambda=lo+(hi-lo)clip(1-ratio/near,0,1)^2. No es metaaprendizaje ni planificación anticipativa. Termina reached, stalled, iteration_limit; status de API separado de convergencia. Solución local no certifica factibilidad/optimalidad global. La traza conserva ocho campos por compatibilidad: residual después del paso, espectro anterior; fila 0 sin diagnóstico. Los adaptadores interpret_trace/cin_traza explicitan esto; no inventan espectros posteriores. Ver SPEC_MP_F4_E.md.

## Responsabilidades de dependencias
NumAlg 1.2.0 commit 695af3e311f42e9b931d9541d01bc447bd61f5cf: normas, GEMM/GEMV/AXPY, SVD, rank, pinv, project, Tikhonov, LU y AD. GeoAlgSpa 1.0.0 commit 1c6c574d97b0c5f746fe0dadd7e5fcdbf14c7804: poses, Exp/Log, adjuntos, acción geométrica, Jacobianos. CinEstArt organiza topología y composición, no reemplaza motores. Las referencias R/NumPy verifican, no constituyen fallback.

## Validez científica y rendimiento
Se conservaron 21 fuentes, encabezados y tests de 0.6.0 byte por byte. Evidencia histórica macOS: 93.889 Release, 93.889 ASan/UBSan, Python 230.553, R 199.600, 26 símbolos y 4 consumidores instalados. Total 524.042 sin repetir sanitizer. Los recuentos son verificaciones, no unidades estadísticas independientes. 151 condiciones Python E: 143 alcanzadas, 7 estancadas, 1 límite. Benchmark E anterior: tareas prismáticas lineales, no caracteriza IK no lineal general. Se añade benchmark no lineal de 5 casos × 3 estrategias × 10 repeticiones, aún pendiente de ejecución completa. No garantiza tiempo real ni seguridad física. Ver evidence/STATUS.md, TRAZABILIDAD_FINAL.csv y docs/API_ABI_1.0.0.md.
