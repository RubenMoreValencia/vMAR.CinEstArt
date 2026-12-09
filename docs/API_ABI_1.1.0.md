# API/ABI — vMAR.CinEstArt 1.1.0

The [1.0.0 catalog](API_ABI_1.0.0.md) is historical and its 26 symbols remain unchanged. Four additive public symbols are defined in [second_order.h](../include/vmar_cinestart/second_order.h):

| Symbol | Contract |
|---|---|
| vmar_cin_motion2 | Poses, body twists, derivatives and bias per body |
| vmar_cin_point_acceleration | World Cartesian velocity/acceleration of fixed local point |
| vmar_cin_motion2_bridge | 32 doubles per body: pose14, V6, A6, bias6 |
| vmar_cin_point_acceleration_bridge | Six doubles: velocity3, acceleration3 |

Fixed-root scalar profile. All capacities in elements, no alias, staged numerical output, no gravity. Body acceleration is d(body twist)/dt; bias is acceleration(q,v,0). R: cin_movimiento2 and cin_aceleracion_punto; Python: vmar_cinestart.second_order.motion2 and point_acceleration. CMake exact version 1.1.0; SOVERSION 0 retained, no universal binary compatibility claim. [Specification](SPEC_MP_F4_EXT_A.md) · [30-symbol evidence](../evidence/EXT_A/local_gates/public-symbols.txt).
