# Expediente CIN-H02 — vMAR.CinEstArt 1.2.0

**Estado:** gates C23, Python y R aprobados en macOS; CIN-H02 listo para versionado local. El benchmark apareado se ejecutó (50 condiciones); sus datos por condición deben incorporarse desde el directorio de aceptación antes del commit.  
**Base preservada:** CinEstArt 1.1.0 MP-F4-EXT-A; NumAlg 1.2.0 y GeoAlgSpa 1.0.0 se mantienen fijados.  
**Consumidor de referencia:** DinDifMBody F5-S; no se actualiza ni migra en esta entrega.

## Decisión según la Directiva DEH

CIN-H01 se conserva: CinEstArt ya proporciona FK, Jacobianos, tangentes, velocidades, segundo orden (`motion2`) y aceleración de puntos. CIN-H02 se abre por una necesidad observada en el consumidor F5-S. `vmar_dmb_model` guarda cuerpos, orden/offsets, ejes y poses locales; las evaluaciones actuales de energía, inversa y directa vuelven a llamar a `vmar_cin_motion2`, que reconstruye/valida la topología en cada estado. La evaluación de energía recorre los cuerpos con masa y consulta la aceleración cartesiana de sus centros llamando por separado a `vmar_cin_point_acceleration`. La composición actual no expone un objeto cinemático preparado ni una evaluación de varios puntos sobre una única propagación.

El trabajo crea un modelo cinemático inmutable preparado y una operación para evaluar un lote de tareas de punto. La cuantía del beneficio de tiempo y el coste de memoria se deben medir antes de aceptar 1.2.0; la existencia de llamadas repetidas justifica el experimento, no garantiza aceleración.

## API aditiva

- `vmar_cin_prepared_create`: copia y valida topología, ejes y poses locales; genera un handle opaco e inmutable.
- `vmar_cin_prepared_query` / `vmar_cin_prepared_storage_bytes`: informa dimensiones y memoria de preparación.
- `vmar_cin_motion2_prepared`: evalúa poses, velocidades, aceleraciones corporales y sesgos con orden/offsets ya preparados.
- `vmar_cin_tasks2_prepared`: propaga segundo orden una sola vez y calcula posición, velocidad cartesiana, aceleración y sesgo para hasta 256 puntos fijos, posiblemente sobre cuerpos distintos.
- `vmar_cin_prepared_destroy`: libera el handle. El API R usa external pointer con finalizador; Python ofrece `PreparedModel.close()` y context manager.

La creación realiza una asignación acotada una sola vez. Las evaluaciones no asignan memoria, no mutan el modelo y no escriben resultados parcialmente si falla una tarea. La misma instancia puede evaluarse desde hilos distintos mientras no se destruya. Los handles son locales al proceso: no se serializan ni se comparten entre procesos. Los arreglos de estado y salida siguen las capacidades y unidades de EXT-A.

La operación de tareas cubre puntos cartesianos fijos sobre cuerpos. No agrega control de orientación, planificación, IK multiobjetivo, contacto, raíz flotante, articulaciones multidimensionales, una matriz densa `Jdot`, ni productos `Jdot·v` adicionales. El sesgo de punto ya disponible proporciona la aceleración de sesgo para el punto indicado. Por tanto CIN-H03 no se abre en 1.2.0.

## Fronteras de dependencia

- Se preservan las 30 funciones/símbolos C23 y pruebas A–E + EXT-A de 1.1.0; se añaden APIs C23 para preparación y evaluación de CIN-H02. SOVERSION permanece en 0.
- GeoAlgSpa sigue resolviendo geometría/álgebra espacial; NumAlg sigue resolviendo álgebra numérica. No se replica ninguno de esos motores.
- `find_package(vmar_geoalgspa 1.0.0 EXACT)` queda como pin de CinEstArt 1.2.0: CIN-H02 no necesita los símbolos nuevos de GeoAlgSpa 1.1.0. No se migra automáticamente ningún consumidor.
- DinDifMBody se conserva sin cambios. Su integración con el handle preparado se difiere a una revisión independiente de consumidor y requiere aceptar primero CinEstArt 1.2.0.

## Resultado de aceptación

Los seis criterios técnicos de aceptación se ejecutaron y aprobaron en macOS Intel el 11 de diciembre de 2026: regresiones C23 y ASan/UBSan, paridad y pruebas de frontera, consumidores instalados, R CMD check y testthat, Python pytest y oráculo independiente, y benchmark apareado de 50 condiciones. Los conteos y resultados se registran en el [acta](ACTA_ACEPTACION_CIN_H02_1.2.0.md). Antes del commit, copia el CSV original del benchmark y los recibos de `$CIN_WORK/evidence` a `evidence/CIN_H02_1.2.0/` y actualiza el manifiesto.

El benchmark mide esta máquina y esta carga; no certifica tiempo real ni demuestra una mejora general. La preparación reduce las llamadas a `vmar_cin_topology` a una por modelo, propiedad estructural del diseño.

Los resultados de aceptación están resumidos en el [acta](ACTA_ACEPTACION_CIN_H02_1.2.0.md); el CSV original del benchmark del Mac debe acompañar la carpeta versionada.
