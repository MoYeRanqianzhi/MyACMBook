template <class F> void submasks(unsigned mask, F visit) {
    for (unsigned s = mask; ; s = (s - 1) & mask) {
        visit(s);
        if (!s) break;  // 空集已经访问过；再算一次 (0 - 1) & mask 会回到 mask
    }
}
