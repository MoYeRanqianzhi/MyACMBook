// 从低位到高位，依次返回 mask 中每个 1 所在的位的下标。mask 为 0 时返回空数组。
vector<int> setBits(ull mask) {
    vector<int> pos;
    while (mask) {
        pos.push_back(countr_zero(mask));
        mask &= mask - 1;  // 最低的一位 1 变成 0，其余不变。
    }
    return pos;
}
