Circle enclosing(vector<D> p, mt19937& rng) {
    shuffle(all(p), rng);
    Circle c{{0,0}, 0};
    auto outside = [&](D q) { return abs(q-c.o) > c.r + eps; };
    for (int i = 0; i < sz(p); i++) {
        if (i && !outside(p[i])) continue;
        c = {p[i], 0};
        for (int j = 0; j < i; j++) {
            if (!outside(p[j])) continue;
            c = {(p[i]+p[j]) / R(2), abs(p[i]-p[j]) / 2};
            for (int k = 0; k < j; k++) {
                if (!outside(p[k])) continue;
                // 三个边界点确定外接圆。以 p[i] 为原点计算，
                // 避免先把很大的坐标平方再相减，减小舍入误差。
                D u = p[j]-p[i], v = p[k]-p[i];
                D offset = D(0,1) * (norm(v)*u - norm(u)*v) / (2*det(u,v));
                c = {p[i]+offset, abs(offset)};
            }
        }
    }
    return c;
}
