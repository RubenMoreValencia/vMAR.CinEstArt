# Catálogo público y contrato API/ABI — 1.0.0 HF1
26 símbolos conservados. La comprobación 1.0.0 se ejecutó en macOS: 26/26 símbolos ([registro](../evidence/Final_local_gates/public-symbols.txt)) y cuatro consumidores instalados. SOVERSION 0 se conserva por compatibilidad con la interfaz existente; la versión de paquete CMake es exacta 1.0.0. No se afirma compatibilidad binaria universal entre compiladores, arquitecturas o plataformas. Firmas normativas: encabezados públicos.

| Bloque | Símbolo | Encabezado |
|---|---|---|
| A | `vmar_cin_topology` | `core.h / cinestart.h` |
| A | `vmar_cin_joint_twist` | `core.h / cinestart.h` |
| A | `vmar_cin_topology_flat` | `core.h / cinestart.h` |
| A | `vmar_cin_topology_bridge` | `core.h / cinestart.h` |
| A | `vmar_cin_twist_bridge` | `core.h / cinestart.h` |
| A | `vmar_cin_joint_pose` | `core.h / cinestart.h` |
| A | `vmar_cin_pose_bridge` | `core.h / cinestart.h` |
| B | `vmar_cin_fk` | `fk.h` |
| B | `vmar_cin_relative` | `fk.h` |
| B | `vmar_cin_point` | `fk.h` |
| B | `vmar_cin_fk_flat` | `fk.h` |
| B | `vmar_cin_fk_bridge` | `fk.h` |
| B | `vmar_cin_relative_bridge` | `fk.h` |
| B | `vmar_cin_point_bridge` | `fk.h` |
| C | `vmar_cin_jacobians` | `differential.h` |
| C | `vmar_cin_tangents` | `differential.h` |
| C | `vmar_cin_velocities` | `differential.h` |
| C | `vmar_cin_diff_flat` | `differential.h` |
| C | `vmar_cin_diff_bridge` | `differential.h` |
| D | `vmar_cin_diagnostic_size` | `diagnostic.h` |
| D | `vmar_cin_diagnostic` | `diagnostic.h` |
| D | `vmar_cin_diagnostic_bridge` | `diagnostic.h` |
| E | `vmar_cin_inverse_size` | `inverse.h / ik.h` |
| E | `vmar_cin_inverse` | `inverse.h / ik.h` |
| E | `vmar_cin_ik` | `inverse.h / ik.h` |
| E | `vmar_cin_ik_bridge` | `inverse.h / ik.h` |

## Transporte y memoria
Todos los tamaños son elementos, no bytes. C tipado usa size_t; interfaces flat/bridge usan enteros con signo y arreglos double. No hay alias salvo contrato explícito; memoria válida/alineada, buffers disjuntos, capacidad de salida declarada. Salidas numéricas transaccionales frente a errores nativos, detalles separados. Estados: 0 OK, 1 argumento, 2 no finito, 3 topología, 4 eje, 5 capacidad, 6 NumAlg, 7 GeoAlgSpa. Diagnóstico semántico y terminación IK no son estados de API. Pose plana R9, t3 y marcos destino/origen; el bridge articular pose recibe 12 doubles y dos marcos aparte. C devuelve Jacobianos 15×nq (3 punto, 6 cuerpo, 6 espacial), tangentes 15×k y velocidades n×12. D y E tienen layouts de salida especificados en diagnostic.h e inverse.h. No se cambió la disposición en Final. Memoria A–C acotada; D/E reservan workspace de NumAlg y resultados heap, sin estado global. n_q≠n_v no soportado en perfil actual.

R: paquete `vmar.cinestart` registra los nueve bridges con aridad extraída del header; R_forceSymbols=TRUE y R_useDynamicSymbols=FALSE. 13 funciones públicas (12 operaciones/configuración y cin_traza). El paquete no recibe DLL como argumento; los scripts de compatibilidad en bindings/R conservan el parámetro dll. Python: Engine + diagnostic, config, ik, interpret_trace; requiere biblioteca externa mediante CINESTART_LIB o path. No se incluyen motores duplicados ni librerías binarias. Gates HF1: [R check](../evidence/Final_local_gates/R-check.log) Status OK y [pytest](../evidence/Final_local_gates/python-pytest.log) 4/4. DOC no modifica firmas, layout ni versiones.
