template <class F> ll ternaryInt(ll l, ll r, F f) {
    while (r - l > 3) {
        ll d = (r - l) / 3, a = l + d, b = r - d;
        if (f(a) <= f(b)) r = b;
        else l = a;
    }
    ll best = l;
    while (l < r) { ++l; if (f(l) < f(best)) best = l; }
    return best;
}

template <class F> double ternaryReal(double l, double r, F f, int steps = 100) {
    while (steps--) {
        double a = lerp(l, r, 1.0 / 3), b = lerp(l, r, 2.0 / 3);
        if (f(a) <= f(b)) r = b;
        else l = a;
    }
    return midpoint(l, r);
}
