"""Prepared fixed-root kinematics and simultaneous point-task evaluation."""
import ctypes as C
from . import D, _doubles, _ints

class _Body(C.Structure):
    _fields_ = [('frame', C.c_uint32), ('parent', C.c_size_t), ('kind', C.c_int)]

class _SO3(C.Structure):
    _fields_ = [('data', D * 9)]

class _SE3(C.Structure):
    _fields_ = [('rotation', _SO3), ('translation', D * 3),
                ('to_frame', C.c_uint32), ('from_frame', C.c_uint32)]

class _Motion(C.Structure):
    _fields_ = [('pose', _SE3), ('velocity', D * 6),
                ('acceleration', D * 6), ('bias', D * 6)]

class _TaskPoint(C.Structure):
    _fields_ = [('body', C.c_size_t), ('point', D * 3)]

class _TaskState(C.Structure):
    _fields_ = [('position', D * 3), ('velocity', D * 3),
                ('acceleration', D * 3), ('bias', D * 3)]

class _Detail(C.Structure):
    _fields_ = [('body', C.c_size_t), ('geo', C.c_int), ('numalg', C.c_int)]

class PreparedModel:
    """An immutable native model. Call ``close`` or use it as a context manager.

    ``home`` rows contain R9, t3, destination frame and source frame. ``tasks``
    are ``(body_index, local_point)`` pairs, with zero-based body indices.
    """
    def __init__(self, engine, frames, parents, kinds, axes, home):
        self._lib = engine.lib
        f, p, k = map(_ints, (frames, parents, kinds))
        n = len(f)
        if not 1 <= n <= 256 or len(p) != n or len(k) != n or len(axes) != n or len(home) != n:
            raise ValueError('model dimensions')
        bodies = (_Body * n)()
        for i in range(n):
            if f[i] <= 0 or p[i] < -1 or p[i] >= n or k[i] not in (0, 1, 2):
                raise ValueError(f'invalid body row {i}')
            bodies[i] = _Body(f[i], C.c_size_t(-1).value if p[i] == -1 else p[i], k[i])
        flat_axes = [x for row in axes for x in _doubles(row, 3)]
        flat_home = [x for row in home for x in row]
        if len(flat_home) != 14*n:
            raise ValueError('home dimensions')
        ax = _doubles(flat_axes, 3*n)
        homes = (_SE3 * n)()
        for i in range(n):
            row = _doubles(flat_home[14*i:14*(i+1)], 14)
            to_frame, from_frame = int(row[12]), int(row[13])
            if row[12] != to_frame or row[13] != from_frame or not (1 <= to_frame <= 0xffffffff and 1 <= from_frame <= 0xffffffff):
                raise ValueError(f'invalid home frame at row {i}')
            homes[i] = _SE3(_SO3((D*9)(*row[:9])), (D*3)(*row[9:12]), to_frame, from_frame)
        handle = C.c_void_p()
        detail = _Detail()
        fn = self._lib.vmar_cin_prepared_create
        fn.argtypes = [C.POINTER(_Body), C.c_size_t, C.POINTER(D), C.c_size_t,
                       C.POINTER(_SE3), C.c_size_t, C.POINTER(C.c_void_p), C.POINTER(_Detail)]
        fn.restype = C.c_int
        status = fn(bodies, n, ax, 3*n, homes, n, C.byref(handle), C.byref(detail))
        if status:
            raise ValueError(f'CinEstArt {status}; body {detail.body}; GeoAlgSpa {detail.geo}')
        self._handle = handle
        self._n = n
        self._nq = sum(1 for kind in k if kind != 0)
        self._closed = False
        self._lib.vmar_cin_prepared_destroy.argtypes = [C.c_void_p]
        self._lib.vmar_cin_prepared_destroy.restype = None
        self._lib.vmar_cin_motion2_prepared.argtypes = [C.c_void_p, C.POINTER(D), C.c_size_t,
            C.POINTER(D), C.c_size_t, C.POINTER(D), C.c_size_t,
            C.POINTER(_Motion), C.c_size_t, C.POINTER(_Detail)]
        self._lib.vmar_cin_motion2_prepared.restype = C.c_int
        self._lib.vmar_cin_tasks2_prepared.argtypes = [C.c_void_p, C.POINTER(D), C.c_size_t,
            C.POINTER(D), C.c_size_t, C.POINTER(D), C.c_size_t,
            C.POINTER(_TaskPoint), C.c_size_t, C.POINTER(_TaskState), C.c_size_t,
            C.POINTER(_Detail)]
        self._lib.vmar_cin_tasks2_prepared.restype = C.c_int

    def _check(self):
        if self._closed or not self._handle:
            raise RuntimeError('prepared model is closed')

    def motion2(self, q, v, a):
        self._check()
        if not (len(q) == len(v) == len(a) == self._nq):
            raise ValueError('q, v and a dimensions')
        q, v, a = (_doubles(x, self._nq) for x in (q, v, a))
        out = (_Motion * self._n)(); detail = _Detail()
        s = self._lib.vmar_cin_motion2_prepared(self._handle, q, self._nq, v, self._nq,
                                                 a, self._nq, out, self._n, C.byref(detail))
        if s:
            raise ValueError(f'CinEstArt {s}; body {detail.body}; GeoAlgSpa {detail.geo}; NumAlg {detail.numalg}')
        return dict(pose=[list(out[i].pose.rotation.data)+list(out[i].pose.translation)+[out[i].pose.to_frame,out[i].pose.from_frame] for i in range(self._n)],
                    velocity=[list(out[i].velocity) for i in range(self._n)],
                    acceleration=[list(out[i].acceleration) for i in range(self._n)],
                    bias=[list(out[i].bias) for i in range(self._n)])

    def tasks2(self, q, v, a, tasks):
        self._check()
        if not (len(q) == len(v) == len(a) == self._nq):
            raise ValueError('q, v and a dimensions')
        if len(tasks) > 256:
            raise ValueError('at most 256 tasks')
        q, v, a = (_doubles(x, self._nq) for x in (q, v, a))
        native = (_TaskPoint * len(tasks))()
        for i, (body, point) in enumerate(tasks):
            body = int(body)
            if not 0 <= body < self._n:
                raise ValueError(f'invalid body index at task {i}')
            native[i] = _TaskPoint(body, (D*3)(*_doubles(point, 3)))
        out = (_TaskState * len(tasks))(); detail = _Detail()
        s = self._lib.vmar_cin_tasks2_prepared(self._handle, q, self._nq, v, self._nq,
            a, self._nq, native, len(tasks), out, len(tasks), C.byref(detail))
        if s:
            raise ValueError(f'CinEstArt {s}; body {detail.body}; GeoAlgSpa {detail.geo}; NumAlg {detail.numalg}')
        return [dict(position=list(x.position), velocity=list(x.velocity),
                     acceleration=list(x.acceleration), bias=list(x.bias)) for x in out]

    def close(self):
        if not self._closed:
            self._lib.vmar_cin_prepared_destroy(self._handle)
            self._handle = C.c_void_p()
            self._closed = True

    def __enter__(self):
        self._check()
        return self

    def __exit__(self, *_):
        self.close()

    def __del__(self):
        try:
            self.close()
        except Exception:
            pass
