#' Interpretar la traza inversa sin alterar su ABI
#' @param resultado Lista devuelta por cin_inversa.
#' @return Data frame con residual posterior, diagnóstico anterior y tipo de paso.
#'   Los diagnósticos iniciales se marcan NA; no se inventa un espectro posterior.
#' @export
cin_traza <- function(resultado) {
  x <- resultado$trace
  names(x) <- c("iteration", "residual_after", "step_norm", "rank_before",
                "classification_before", "lambda_used", "kind", "evaluations")
  x[x$iteration == 0, c("rank_before", "classification_before", "lambda_used")] <- NA_real_
  x
}
