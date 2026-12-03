template <class F> double firstReal(double l, double r, F ok, int steps = 100) {
    while (steps--) {
        double m = midpoint(l, r);
        if (ok(m)) r = m;
        else l = m;
    }
    return r;  // 保留满足条件的一端
}
