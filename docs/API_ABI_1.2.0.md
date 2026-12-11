# API/ABI — vMAR.CinEstArt 1.2.0 CIN-H02

El catálogo A–E / EXT-A de [1.1.0](API_ABI_1.1.0.md) permanece conservado. CIN-H02 incorpora un modelo cinemático opaco y siete funciones C de evaluación y gestión, además de los wrappers registrados de R y Python.

| Símbolo | Propósito |
|---|---|
| `vmar_cin_prepared_abi` | Identifica la convención del objeto preparado (12000). |
| `vmar_cin_prepared_create` | Valida y copia el modelo; prepara una instancia inmutable. |
| `vmar_cin_prepared_query` | Consulta número de cuerpos y dimensiones `nq/nv`. |
| `vmar_cin_prepared_storage_bytes` | Informa el almacenamiento del objeto para esta plataforma. |
| `vmar_cin_prepared_destroy` | Destruye una instancia preparada. |
| `vmar_cin_motion2_prepared` | Evalúa estado de segundo orden reutilizando topología. |
| `vmar_cin_tasks2_prepared` | Evalúa varias tareas de puntos en una propagación. |

El objeto opaco es válido solo en el proceso que lo creó y hasta su destrucción. Su contenido no se serializa. La creación hace una asignación acotada; las evaluaciones no asignan memoria. No se modifica `vmar_cin_body`, `vmar_cin_motion2_state`, las firmas previas ni el significado de SOVERSION 0. La compatibilidad binaria universal no se garantiza: los consumidores CMake nuevos deben solicitar versión exacta 1.2.0.

R: `cin_preparar_modelo`, `cin_movimiento2_preparado`, `cin_tareas2_preparadas`. Python: `PreparedModel`, `motion2` y `tasks2`, con cierre explícito o context manager. Los índices de cuerpo de tareas son base cero; las matrices de puntos son `nt × 3`.
