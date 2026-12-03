// 按从低到高的顺序返回所有值为 1 的位的下标。0 的结果为空。
vector<int> setBits(ull mask) {
    vector<int> pos;
    while (mask) {
        pos.push_back(countr_zero(mask));
        mask &= mask - 1;  // 最低的一位 1 变成 0，其余不变。
    }
    return pos;
}
