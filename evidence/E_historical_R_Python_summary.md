# Registro histórico informado por el investigador — 0.6.0 (09/12/2026)
Transcripción resumida de los resultados de consola del chat, no ejecución de 1.0.0 ni recuperación de CSV originales.
C23 Release y ASan/UBSan: 7/7 suites, 93.889 comprobaciones por modalidad. 26 símbolos, consumidores B–E PASS (transcripción C23 adjunta).
Python A=3648, B=30133, C=113843, D=79502, E=3427 (todos PASS), 151 condiciones (143 reached, 7 stalled, 1 iteration_limit); 36 condiciones de estudio, 182 registros; benchmark 12 × 10.
R A=1464, B=28089, C=147965, D=20523, E=1559 (todos PASS).
Caso 2R: initial_norm=0.5; final_norm=2.035345e-11; iterations=6; evaluations=13; escapes=1; path_length=1.421547; q=(0.5053605,-1.3181161); sigma_max=2.129519; retained_min=0.6820172; reason=reached.
Traza residual: 0.5, 0.4767664, 0.3365266, 0.07728633, 0.003498495, 4.700687e-06, 2.035345e-11.
Benchmark E 256 cuerpos: cadena 29.8301745 ms, árbol 24.4282725 ms; máximo residual global 3.3306690738754696e-16. SHA256 de la biblioteca macOS: b3c8a56bac743710f08c2c09ed3687c60918e371562208fca74790a4e32b9463.
Los 524.042 contrastes acumulados excluyen repetición de sanitizadores; no son muestras independientes.
