// 要先抄 mint。perm 必须列出群中的全部置换，每个恰好一次，包括恒等置换。
Mint orbits(const vector<vector<int>>& perm, int colors) {
    Mint sum = 0;
    for (const auto& p : perm) {
        vector<bool> seen(sz(p)); int cycles = 0;
        for (int i = 0; i < sz(p); i++) if (!seen[i]) {
            ++cycles;
            for (int j = i; !seen[j]; j = p[j]) seen[j] = true;
        }
        sum += Mint(colors).pow(cycles);
    }
    return sum / Mint(sz(perm));
}
