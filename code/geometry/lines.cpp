using R = long double;
using D = complex<R>;  // 实部是 x，虚部是 y。abs(v) 是长度，norm(v) 是长度平方。
constexpr R eps = 1e-12L;
int sgn(R x) { return (x > eps) - (x < -eps); }
R det(D u, D v) { return imag(conj(u) * v); }
R inner(D u, D v) { return real(conj(u) * v); }
D rotateBy(D v, R angle) { return v * polar(R(1), angle); }
// a + t*u 与 b + s*v 的唯一交点。方向已经归一化，行列式就是夹角的正弦。
optional<D> lineHit(D a, D u, D b, D v) {
    u /= abs(u); v /= abs(v);
    R den = det(u, v);
    if (!sgn(den)) return nullopt;
    return a + u * (det(b - a, v) / den);
}
R lineDist(D a, D b, D p) { return abs(det((b-a) / abs(b-a), p-a)); }
R segDist(D a, D b, D p) {
    D u = b - a;
    if (a == b) return abs(p-a);
    R t = clamp(inner(p-a, u) / norm(u), R(0), R(1));
    return abs(p - (a + t*u));
}
