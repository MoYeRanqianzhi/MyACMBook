// 先比行，再比列，最后比编号；取出最小记录的坐标。
pair<int, int> firstCell(tuple<int, int, int> a, tuple<int, int, int> b) {
    auto [row, col, id] = min(a, b);
    return {row, col};
}
