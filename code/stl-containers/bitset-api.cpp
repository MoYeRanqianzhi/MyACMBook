// 第 i 位为 1 表示能凑出总重量 i。每件物品最多取一次，只记录 0 到 63 的重量。
bitset<64> reachable(const vector<int>& weights) {
    bitset<64> b;
    b.set(0);
    for (int w : weights) b |= b << w;  // 等号右边仍是加入 w 之前的状态。
    return b;
}
