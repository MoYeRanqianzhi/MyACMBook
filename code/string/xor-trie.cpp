struct XorTrie {
    vector<array<int, 2>> nx{{}};
    void insert(uint32_t x) {
        int u = 0;
        for (int i = 31; i >= 0; i--) {
            int b = (x >> i) & 1;
            if (!nx[u][b]) {
                nx[u][b] = nx.size();
                nx.push_back({});
            }
            u = nx[u][b];
        }
    }
    // 树中至少要有一个数。从最高位往低位走，每一位都尽量让异或结果为 1。
    uint32_t maxXor(uint32_t x) const {
        uint32_t ans = 0;
        int u = 0;
        for (int i = 31; i >= 0; i--) {
            int b = (x >> i) & 1;
            if (nx[u][b ^ 1]) b ^= 1, ans |= uint32_t(1) << i;
            u = nx[u][b];
        }
        return ans;
    }
};
