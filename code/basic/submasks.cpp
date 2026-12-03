template <class F> void submasks(unsigned mask, F visit) {
    for (unsigned s = mask; ; s = (s - 1) & mask) {
        visit(s);
        if (!s) break;  // 再减一次就会回到 mask
    }
}
