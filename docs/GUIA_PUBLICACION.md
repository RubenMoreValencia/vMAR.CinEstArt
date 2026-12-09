# Distribución y mantenimiento de vMAR.CinEstArt

Repositorio público: [RubenMoreValencia/vMAR.CinEstArt](https://github.com/RubenMoreValencia/vMAR.CinEstArt). Versión matemática 1.0.0; MP-F4-Final HF1 validado el 2026-12-09. MP-F4-Final-DOC actualiza documentación, no el motor.

## Reproducción local

Clonar y seguir [README](../README.md) o [English README](../README.en.md). Verificar SHA256SUMS con `python3 scripts/manifest_final.py`. Ejecutar gates C23, R y Python para validar otro entorno. La carpeta build-mpf4final queda ignorada; no publicar binarios, entornos virtuales, cachés ni datos privados. Tras los tres PASS, `bash scripts/consolidar_gates_final.sh` consolida los recibos locales y la documentación R; no publica automáticamente. Conservar procedencia y versión de evidencias históricas.

## Actualizar desde GitHub Desktop

1. Abrir la carpeta local existente, no crear otro repositorio. Comprobar el remoto.
2. Fetch origin y Pull origin para sincronizar main antes de editar. Si hay cambios locales, preservar el trabajo; no forzar ni sobrescribir.
3. Revisar Changes, documentación y archivos excluidos. Después de cambios intencionales, ejecutar `python3 scripts/manifest_final.py --write` y `python3 scripts/manifest_final.py`.
4. Crear un commit descriptivo y Push origin. Una edición exclusivamente documental no exige recompilar si código, contratos y binarios permanecen idénticos.
5. Antes de un tag/release definitivo, confirmar autorización del investigador y resolver formalmente la delimitación científica y documentos rectores pendientes. DOC no crea tag/release.

Los [recibos HF1](../evidence/Final_local_gates/) y el [estado científico](../evidence/STATUS.md) distinguen resultados de planes futuros. El manifiesto no verifica archivos ignorados ni sustituye las pruebas matemáticas.
