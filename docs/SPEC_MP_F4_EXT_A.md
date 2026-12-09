# MP-F4-EXT-A — segundo orden cinemático · 1.1.0 validado

Alcance cerrado: contrato EXT-0, perfil F5-S de raíz fija y articulaciones escalares. No se implementa planificación, integración temporal, dinámica, coordenadas no escalares, Jdot denso, contactos ni optimización. Sin dependencia matemática externa; NumPy solo puede intervenir en regresiones históricas D/E. El nuevo oráculo Python utiliza exclusivamente la biblioteca estándar; R usa base R como referencia. R/Python consumidores invocan el motor C23.

## Contrato

Ver `include/vmar_cinestart/second_order.h`. `motion2` devuelve por cuerpo T_Wi, Vb, Ab=dVb/dt y cb=Ab(q,v,0), en orden de entrada. Se reutilizan FK y topología existentes; el recorrido adicional recompone la arista local (evita restar grandes traslaciones mundiales). X_i=Ad(T_ip), S_i=joint_twist(kind,axis,1) para móvil. V_i=X_i V_p+S_i v_i; A_i=X_i A_p+S_i a_i+ad(V_i)(S_i v_i); c_i=X_i c_p+ad(V_i)(S_i v_i). Raíz fija V=A=c=0. Fijas heredan por X_i. Para punto local constante p, ydot=R(u+omega×p), yddot=R(b+omega×u+alpha×p+omega×(omega×p)). Ab=[alpha;b] no es aceleración cartesiana lineal. Pasar cb permite obtener sesgo puntual. GeoAlgSpa realiza los productos cruzados espaciales y transformaciones, NumAlg realiza axpy/scale/gemv. No gravedad en CinEstArt.

Salida tipada `vmar_cin_motion2_state` por cuerpo; puente de 32 doubles por fila (pose14, V6, A6, c6). Índices de padres base cero en FFI, -1 raíz. El contrato de errores, buffers disjuntos y escritura transaccional sigue el de 1.0.0. Nuevo detalle con body, geo, numalg. No heap propio en recorrido; pila acotada por 256 cuerpos. Preparación y FK aún incluyen validación topológica; no afirmar coste total lineal ni plazo real-time. Benchmark incluye FFI y toda la preparación. Las nuevas dos operaciones y dos bridges elevan API a 30 símbolos. No se cambia ninguna firma anterior. SOVERSION 0 permanece; el paquete CMake exige 1.1.0 para los nuevos consumidores. La regla ExactVersion requiere reconfigurar consumidores CMake con versión nueva, no se promete compatibilidad universal binaria.

## Aceptación

SO-01–SO-11: prueba nativa, oráculos de transformaciones homogéneas, identidad c=A(q,v,0), A-c=J_b a, punto analítico 2R, tamaños hasta 256, entrada permutada, errores y salida intacta. SO-12: regresión A–E, 8 suites Release y sanitizadores, 30 símbolos y 5 consumidores instalados (incluido preflight 1R gravedad/torque con GeoAlgSpa), R CMD check Status OK, 5 pytest, oráculos R/Python y benchmark. El preflight no es una implementación de dinámica multicuerpo. Solo después de gates efectivos se propone abrir F5-S. No exige ampliar EXT-B/C antes de F5-S. Ver `evidence/EXT_A/STATUS.md`.

## Resultado de aceptación (2026-12-09)

Los gates C23, R y Python y el preflight F5-S se aprobaron en macOS Intel. RDOC regeneró los dos Rd; R CMD check Status: OK. Véase [evidencia consolidada](../evidence/EXT_A/STATUS.md). El contrato matemático anterior permanece sin cambios.
