using Wide = __int128;
Wide detI(Pt a, Pt b) { return Wide(a.x) * b.y - Wide(a.y) * b.x; }
Wide normI(Pt a) { return Wide(a.x) * a.x + Wide(a.y) * a.y; }
// 浮点做法的排序键是 (角度, 长度平方)。零向量的角度设为 -1，排在最前。
auto angleKey(Pt p) {
    if (p == Pt{}) return pair{-1.L, Wide(0)};
    long double a = atan2l(p.y, p.x);
    if (a < 0) a += 2 * acosl(-1);
    return pair{a, normI(p)};
}
int side(Pt a, Pt b, Pt p) {
    Wide v = detI(b - a, p - a);
    return (v > 0) - (v < 0);
}
// 从正 x 轴逆时针排一圈。同一条射线按长度排，零向量排在最前。
bool polarLess(Pt a, Pt b) {
    auto half = [](Pt p) { return p.y < 0 || (p.y == 0 && p.x < 0); };
    if (half(a) != half(b)) return half(a) < half(b);
    Wide v = detI(a, b);
    return v ? v > 0 : normI(a) < normI(b);
}
bool onSeg(Pt a, Pt b, Pt p) {
    return side(a, b, p) == 0 && min(a.x,b.x) <= p.x && p.x <= max(a.x,b.x)
                              && min(a.y,b.y) <= p.y && p.y <= max(a.y,b.y);
}
bool meet(Pt a, Pt b, Pt c, Pt d) {
    if (onSeg(a,b,c) || onSeg(a,b,d) || onSeg(c,d,a) || onSeg(c,d,b)) return true;
    return side(a,b,c) * side(a,b,d) < 0 && side(c,d,a) * side(c,d,b) < 0;
}
