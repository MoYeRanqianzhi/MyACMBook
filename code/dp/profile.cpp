ll domino(int h, int w) {
    int end = 1 << w, top = end >> 1;
    vector<ll> f(end), g(end); f[0] = 1;
    for (int i = 0; i < h; ++i) for (int j = 0; j < w; ++j) {
        fill(all(g), 0);
        for (int s = 0; s < end; ++s) if (f[s]) {
            int t = s >> 1;
            if (s & 1) g[t] += f[s];  // 当前格已被前面放的骨牌占了，直接跳过
            else {
                if (j + 1 < w && !(s & 2)) g[t | 1] += f[s];
                if (i + 1 < h) g[t | top] += f[s];
            }
        }
        swap(f, g);
    }
    return f[0];
}
