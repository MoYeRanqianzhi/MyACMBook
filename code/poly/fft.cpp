using Complex = complex<long double>;
void fft(vector<Complex>& a, bool inv) {
    int n = sz(a);
    for (int i = 1, j = 0; i < n; i++) {
        int k = n >> 1;
        while (j & k) j ^= k, k >>= 1;
        j ^= k; if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len *= 2) {
        auto w = polar(1.L, (inv ? -2 : 2) * acos(-1.L) / len);
        for (int i = 0; i < n; i += len) {
            Complex z = 1;
            for (int j = 0; j < len/2; j++, z *= w) {
                auto u = a[i+j], v = a[i+j+len/2] * z;
                a[i+j] = u+v; a[i+j+len/2] = u-v;
            }
        }
    }
    if (inv) for (auto& x : a) x /= n;
}
vector<ll> fftProduct(const vector<int>& a, const vector<int>& b) {
    if (a.empty() || b.empty()) return {};
    int need = sz(a) + sz(b) - 1, n = bit_ceil((unsigned)need);
    vector<Complex> x(n), y(n);
    copy(all(a), x.begin()); copy(all(b), y.begin());
    fft(x, false); fft(y, false);
    for (int i = 0; i < n; i++) x[i] *= y[i];
    fft(x, true); vector<ll> ans(need);
    for (int i = 0; i < need; i++) ans[i] = llround(x[i].real());
    return ans;
}
