vector<vector<ll>> floyd(vector<vector<ll>> d) {
    int n = sz(d);
    for (int k = 0; k < n; ++k) for (int i = 0; i < n; ++i) {
        if (d[i][k] == LINF) continue;
        for (int j = 0; j < n; ++j) if (d[k][j] != LINF)
            d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    }
    return d;
}

template<size_t N>
vector<bitset<N>> closure(vector<bitset<N>> reach) {
    for (int k = 0; k < sz(reach); ++k)
        for (auto& row : reach) if (row[k]) row |= reach[k];
    return reach;  // 走零步是否算到达，由调用者传入前是否设置对角线决定
}
