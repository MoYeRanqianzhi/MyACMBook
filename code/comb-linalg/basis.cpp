struct Basis {
    array<ull, 64> b{};
    ull reduce(ull x) const {
        for (int i = 63; i >= 0; i--) x = min(x, x ^ b[i]);
        return x;
    }
    bool insert(ull x) {
        x = reduce(x);
        if (!x) return false;
        b[bit_width(x) - 1] = x;  // 还没有以这一位为最高位的基向量
        return true;
    }
    ull maximum(ull x = 0) const {
        for (int i = 63; i >= 0; i--) x = max(x, x ^ b[i]);
        return x;
    }
};
