# MP-F4-EXT-0 | Contrato consumidor DinDifMBody
**Fecha:** 2026-12-09 · **Investigador:** Rubén Alexander More Valencia · DSNeuralRNAS / vMAR

**Estado:** especificación técnica y referencia matemática ejecutadas. Candidato de contrato para ratificación. No modifica ni certifica una nueva versión nativa. CinEstArt 1.0.0 HF1/DOC queda congelado. El Plan Maestro conserva sus requisitos generales.

## 1. Trazabilidad y decisiones
Plan_Maestro_vMAR_MP-F0-E_EC_MP-F1-Final_NumAlg_1.2.0.docx: matriz D05 (DinDifMBody consume CinEstArt, GeoAlgSpa y NumAlg); familias fundacionales (CinEstArt 22 requisitos, DinDifMBody 24); secuencia MP-F4/F5/F6 (SPEC-04–06, SPEC-03/07, SPEC-08 parcial); evolución NumAlg. Se inspeccionó el documento original, tablas 13–16 y 34 (índices desde cero de python-docx). SPEC originales y D04 literal no recuperados. No se reconstruye su texto ni se declara su cumplimiento total.

- C01: primer consumidor F5-S: árbol de raíz fija, articulaciones fijas/revolutas/prismáticas; nq=nv. 1–256 cuerpos, 0–255 coordenadas. Sin lazos, contactos, base flotante, masas nulas ni integración interna. La exclusión de masas nulas es una decisión de perfil basada en GeoAlgSpa, no una propiedad necesaria de toda dinámica multicuerpo.
- C02: segundo orden cinemático mínimo; no materializar Jdot completo para F5-S. Exponer acción sesgo y aceleración por cuerpo. DinDifMBody es responsable de fuerzas, inertias asignadas, gravitación, propagación dinámica y campo; GeoAlgSpa ya implementa operadores espaciales.
- C03: conservar 26 símbolos, sus contratos y tests de 1.0.0. Nuevos símbolos aditivos propuestos para 1.1.0; validar ABI antes de publicar. No forzar migración de consumidores.
- C04: admitir avance de F5-S solo después de gate EXT-A y preflight consumidor. Generalización nq≠nv (EXT-B/C) es requisito histórico pendiente, no requisito para el perfil escalar inicial. Ratificar esta delimitación; no declarar cierre de todos los requisitos MP-F4.
- C05: rendimiento preparado/workspace se incorpora si el benchmark demuestra coste de preparación repetida; no prometer tiempo real. El contrato mínimo ya evita heap en la propagación de segundo orden con buffers acotados.
- C06: referencias temporales analíticas para F5/F6; PlanTray no es dependencia inicial. Opt se adelanta solo cuando exista un problema restringido concreto; no usar pseudoinversa como sustituto silencioso de una dinámica singular.

## 2. Evidencia inspeccionada
- CinEstArt: repositorio https://github.com/RubenMoreValencia/vMAR.CinEstArt, rama main consultada 2026-12-09, core.h blob c53d86b40be06fd7805d11a09378237a5a09b6e3, fk.h 2a2dea777570bc3f343bc50cbe71d4b7023858cc, differential.h 71d2e8ebbc942edc54c2c7cda55aeeff5b5c9230, src/differential.c 5dd3334c5c62b1cd9b7de4c64384949d49ea3667, src/joint.c feea383dc11fcdea95963af41de854dcb2feb424. Además se inspeccionó el ZIP candidato 1.0.0 para el código completo de FK y diferencial. El gate HF1 validó el mismo motor matemático, según recibos e historial; no se recompiló aquí.
- GeoAlgSpa 1.0.0 pin 1c6c574d97b0c5f746fe0dadd7e5fcdbf14c7804, spatial.h blob 53a4057fe04a021b8876c6a9359a425ac858ff5a, src/spatial.c 2530e461aea63215062c1585ef6d408d97da19a0. Implementa motion, force, cross_motion, cross_force, inertia, inertia_check, inertia_reframe, momentum, energy, power. Inercia central físicamente válida con tolerancia 1e-12; masa estrictamente positiva. Esto no garantiza que la masa generalizada sea SPD en todas las configuraciones.
- NumAlg 1.2.0 pin 695af3e311f42e9b931d9541d01bc447bd61f5cf; ZIP vMAR.NumAlg inspeccionado (factorization.h, linear.h, matrix.h, vector.h): vmar_nab_cholesky, vmar_nab_cholesky_solve, vmar_na_dot, vmar_na_gemv, GEMM, workspace. Verificar capacidades/status conforme a encabezados al implementar, no duplicar solver.
- vMAR_Proyecto.zip, vMAR/include/vmar/vmar.h: API 0.1.16 en esa copia, vmar_field_fn, vmar_workspace_required, vmar_step Euler/RK4. Es referencia inspeccionada, no certificación de la revisión remota vigente. F5-G debe fijar el commit actual aprobado y validar adaptador. No se da por verificado el adaptador EQUDIF actual.

## 3. Convenciones del contrato
T_AB mapea B a A. R activa diestra. Twists angulares primero [omega; u], fuerzas [momento; fuerza], SI; q revoluta en rad y prismática en m, velocidad y aceleración derivadas temporales correspondientes. Matrices C por filas. i identifica cuerpo en orden de entrada; padre p(i), raíz parent=SIZE_MAX; transporte -1. Marcos positivos únicos, offsets SIZE_MAX para raíz y fijas. q, v, a orden de articulaciones no fijas según entrada (no recorrido). home[root] T_Wroot constante; W externo o identidad raíz según FK. S_i constante en marco hijo para T_pi=H_i Exp(q_i S_i); fijo S=0. X_i = Ad(T_ip) = Ad(T_pi^-1), transforma twist padre a hijo. Todos los operandos sin etiqueta de Geo deben expresarse en el marco exigido. No usar la componente lineal de twist espacial como velocidad cartesiana del origen.

## 4. Ecuaciones del segundo orden (EXT-A)
Para raíz fija V_r=A_r=c_r=0. Para cada hijo:

V_i = X_i V_p + S_i v_i

A_i = X_i A_p + S_i a_i + ad(V_i)(S_i v_i)

c_i = X_i c_p + ad(V_i)(S_i v_i), equivalente a A_i(q,v,a=0)

Aquí A_i=dV_i/dt en coordenadas corporales; c_i sesgo corporal. ad es vmar_geo_spatial_cross_motion. A_i=J_b,i a+c_i. Para fijo se hereda por X_i; no hay coordenada. Para espacial V_s=Ad(T_Wi)V_i, A_s=Ad(T_Wi)A_i (la contribución ad(V_s)V_s es cero). Para punto local constante p, V_i=[omega;u], A_i=[alpha;b]:

- y=R p+t
- ydot=R(u+omega×p)
- yddot=R[b+omega×u+alpha×p+omega×(omega×p)]

Sesgo puntual: misma expresión con A_i=c_i, V_i inalterado. Para punto móvil serían necesarios términos dp/dt, d²p/dt² y 2 omega×dp/dt; se difieren. Esta semántica diferencia derivada del twist y aceleración cartesiana. Validar gravedad exclusivamente en dinámica; no introducirla en raíz cinemática.

## 5. API semántica propuesta (no implementada)
Nuevo encabezado second_order.h. Los nombres no están aún registrados como ABI.

1. vmar_cin_motion2: inputs idénticos a FK (b,n,axes,ac,home,hc,q,qc) más v,vc y a,alc; outputs por cuerpo en orden de entrada: pose absoluta n elementos SE3; Vb n×6, Ab n×6, cb n×6; opcionalmente acción espacial con flags explícitos en diseño definitivo. Capacidades en elementos. Alternativa mínima: salida estructurada por cuerpo con campos separados, versión de layout y funciones puente; fijar firma después de revisión C23. Todos los campos obligatorios se validan, incluso a=0; vc=alc=qc=nv. n=1,nq=0 válido; arrays de coordenadas NULL iff longitud cero. Un recorrido lógico de árbol para segundo orden, reutiliza composición/orden existentes. No recalcular Jacobianos densos por cuerpo. La implementación no debe afirmar complejidad total O(n) si conserva validación topológica O(n²); distinguir preparación y propagación.
2. vmar_cin_point_acceleration: recibe pose T_Wi, Vb, Ab, punto fijo p; devuelve ydot, yddot de tres elementos en W. El consumidor puede pasar cb para sesgo. Reutilizar operaciones Geo/NumAlg; no implementar álgebra general duplicada.
3. Gate consumidor: recuperar X_i mediante relative o pose articular y adjunto de Geo; S_i mediante joint_twist con q=1 para móvil y 0 para fijo. Si medición identifica coste, ampliar motion2 con pose relativa por arista, S_i y orden/offsets explícitos o modelo preparado, sin romper firmas anteriores. No reconstruir validación topológica en DinDifMBody.

Validación: finitud, capacidad, marcos/ejes/topología del contrato FK, sin alias, memoria alineada, salida numérica transaccional; detalle identifica cuerpo/código Geo y NumAlg (definir detalle nuevo sin alterar existente). Sin malloc en recorrido cinemático, buffers acotados por perfil; tamaños y stack medidos. Códigos A existentes preservados, detalle de diagnóstico separado. Tests de error deben confirmar ausencia de escritura parcial. R/Python mantienen índices de cuerpo base cero, documentación roxygen2/Rd y tests; no fallback matemático.

## 6. Contrato dinámico F5-S
Inercia espacial I_i en marco corporal, masa m>0, centro c local, tensor central 3×3, comprobar invariantes con GeoAlgSpa. Raíz fija: definir si su masa se incluye en energía potencial constante y reacción; no genera coordenada. Gravedad uniforme g_W (m/s²); fuerza externa por cuerpo Fext_i expresada en marco y origen corporal, signo positiva aplicada al cuerpo. Convertir fuerzas de otros marcos con acción dual; documentar cambio del punto de aplicación. No confundir gravedad física con pseudoaceleración de base RNEA.

Dinámica inversa: efectuar propagación A_i física; si gravedad por pseudoaceleración, iniciar A'_r=[0;-R_Wr^T g_W] y propagar la misma recurrencia (o restar [0;R_Wi^T g_W] de A_i física de cada cuerpo). Elegir una sola convención, no restar gravedad dos veces. F_i=I_i A'_i + cross_force(V_i,I_i V_i)-Fext_i. Retropropagar F_p += X_i^T F_i; tau_i=S_i^T F_i para móvil. cross_force=-ad(V)^T; X_i^T se obtiene con spatial_force(T_pi,F_i). Fijas transmiten fuerza sin tau propia. La reacción raíz puede ofrecerse separada.

M(q) por CRBA posterior; baseline de verificación M[:,j]=ID(q,0,e_j,g=0,Fext=0). h(q,v)=ID(q,v,0,g,Fext=0). Dinámica directa: M a = tau + Qext - h, con Qext=sum J_b,i^T Fext_i. Inicialmente Cholesky de NumAlg si SPD según su política, fallo explícito para masa no factorizable; no introducir amortiguamiento/pseudoinversa sin modelo físico aprobado. ABA cuando exista justificación y contraste pareado. No formar M^-1. En perfil nq=0 la salida articular es vacía y se puede calcular reacción/energía; no llamar al solver de dimensión cero.

Energía K=sum 1/2 V_i^T I_i V_i; U=-sum m_i g_W^T x_COM,i (hasta constante de referencia). Para fuerzas y actuación, d(K+U)/dt=tau^T v+sum Fext_i^T V_i sin disipación; con disipación restar potencia correspondiente. Validar balance en un estado y por integración refinada. No exigir conservación exacta de RK4 a paso finito.

Adaptador de campo: x=[q,v], dim=2*nq; f(t,x)=[v, FD(q,v,tau(t,x),g,Fext(t,x))]. Coincide con vmar_field_fn de copia API 0.1.16; campo llena todas las derivadas, estados/derivadas disjuntos, contexto de modelo y fuerzas propiedad del llamador, error físico/nativo se traduce a VMAR_ERR_FIELD con detalle. Callback sin mutar estado externo en etapas de prueba; el integrador vMAR realiza los pasos. nq=0 se trata como modelo estático, no invocar integrador dim=0 sin soporte explícito. Verificar versión/ABI remota vigente en F5-G. EQUDIF solo por adaptador comprobado. Sin DAE/contacto ni controlador embebido.

## 7. Generalizaciones postergadas con dependencia científica explícita
EXT-B/C: qdot=N(q)v, q⊕δv, Jv=Jq N, S_i(q), sesgo propio dS_i/dt v_i; para cuaterniones nq=4 nv=3, base flotante nq=7 nv=6 en convención elegida. Definir tipos, offsets separados, retraction, difference, marcos y velocidad angular, límites en variedades, IK sobre tangente e integración compatible. El integrador euclidiano de copia vMAR no garantiza invariantes en variedades; auditar antes de consumir. Lazos, restricciones DAE, contacto, optimización y colisiones requieren sus contratos. Jdot completo, multitarea, derivadas de puntos móviles solo con consumidor. PlanTray resuelve geometría/tiempo; CtrlMov seguimiento; no trasladarlos al núcleo.

## 8. Preflight y gates
EXT-0 referencia ejecutada: oracle_second_order.py compara recurrencia con derivadas explícitas de matrices homogéneas (no usa bibliotecas vMAR). 15 modelos, cadenas/árboles 1,2,3,8,17,64,256 con orden permutado, raíz externa constante, articulaciones mixtas y caso 2R. 3541/3541 comparaciones vectoriales, 19128 componentes, max abs 3.9745984e-14. Tolerancia 2e-10 max(1,max|ref|) por vector. Es comprobación de formulación, no prueba C23 ni 19128 muestras independientes.

EXT-A gate futuro: conservar 26 símbolos y regressión A–E; referencia 2R con a=0 y v=(1,2), L1=1.5,L2=1, q=0: yddot=(-10.5,0,0), no cero. Contrastar c con A(q,v,0); A(q,v,a)-c=J_b a; A_s y J_s a; derivadas analíticas/FD convergentes, punto, fijas, ramas, marcos externos, entrada permutada, nq=0 y tamaños máximos. Errores de contratos, ASan/UBSan, consumidor instalado C23, oráculos independientes R/Python, paquete R y pytest, benchmarks de preparación+recorrido vs por separado; informar mediana/percentiles/máximos, no garantía tiempo real. Criterios numéricos iniciales de referencia analítica 2e-10 escala relativa por vector; FD estudiar refinamiento h y fijar tolerancia antes de correr gate. No copiar tolerancias de una magnitud física a otra sin escalas.

F5-S preflight futuro: modelo 1R con inercia Izz_C, masa m, COM l; tau=(Izz_C+m l²) a+m g l sin(q) para q desde vertical inferior, sin fuerzas externas; modelo prismático, 2R, RRP espacial, árbol ramificado, raíz fija transformada. Contrastes ID/FD, energía/potencia, masa simétrica y SPD en modelos seleccionados no degenerados, identidad de virtual work, error por parámetros no físicos, reacción raíz y refinamiento temporal. No abrir implementación de dinámica general antes de fijar invariantes y referencia independiente.

## 9. Decisión de continuidad
EXT-0 entrega el contrato y evidencia de formulación. Propuesta: EXT-A 1.1.0 primero; cuando pase el preflight escalar abrir F5-0/F5-A. EXT-B/C y perfil preparado se programan por necesidad demostrada, sin abandonar obligaciones originales. No se han alterado fuentes ni repositorios, ni publicado tag. La aceptación de alcance escalar por el investigador es independiente de cerrar requisitos generales del Plan Maestro.
