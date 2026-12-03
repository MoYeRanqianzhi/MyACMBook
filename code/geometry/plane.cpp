struct V3 {
    R x, y, z;
    V3 operator-(V3 b) const { return {x-b.x, y-b.y, z-b.z}; }
};
R dot3(V3 a, V3 b) { return a.x*b.x + a.y*b.y + a.z*b.z; }
V3 cross3(V3 a, V3 b) {
    return {a.y*b.z-a.z*b.y, a.z*b.x-a.x*b.z, a.x*b.y-a.y*b.x};
}
struct Plane {
    V3 a, n;  // 平面经过 a，法向量 n 垂直于平面。
    R distance(V3 p) const { return abs(dot3(p-a,n)) / sqrtl(dot3(n,n)); }
};
optional<Plane> plane(V3 a, V3 b, V3 c) {
    V3 n = cross3(b-a, c-a);
    if (!sgn(sqrtl(dot3(n,n)))) return nullopt;
    return Plane{a,n};
}
