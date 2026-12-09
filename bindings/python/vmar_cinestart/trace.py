"""Interpret the versioned eight-field trace without altering the native ABI."""
def interpret_trace(result):
    """Each row contains post-step residual and pre-step spectral diagnosis.

    The initial row has no spectral diagnosis. The final spectrum comes from
    the result header; intermediate accepted-state spectra are not recorded.
    """
    rows=[]
    for row in result["trace"]:
        initial=int(row["iteration"])==0
        rows.append(dict(iteration=int(row["iteration"]), residual_after=row["norm"],
                         step_norm=row["step"], rank_before=None if initial else int(row["rank"]),
                         classification_before=None if initial else int(row["classification"]),
                         lambda_used=None if initial else row["lambda"], kind=int(row["kind"]),
                         evaluations=int(row["evaluations"])))
    return rows
