struct Jump {
    vector<vector<int>> up;
    Jump(vector<int> next, ull limit) : up(max(1, (int)bit_width(limit)), next) {
        for (int j = 1; j < sz(up); ++j)
            for (int i = 0; i < sz(next); ++i)
                up[j][i] = up[j - 1][up[j - 1][i]];
    }
    int go(int x, ull k) const {
        for (int j = 0; k; ++j, k >>= 1)
            if (k & 1) x = up[j][x];  // k 的第 j 位为 1，就再跳 2^j 步
        return x;
    }
};
