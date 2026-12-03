// 位 i 表示总重量 i 可达。每件物品只能取一次，只保留 0 到 63。
bitset<64> reachable(const vector<int>& weights) {
    bitset<64> b;
    b.set(0);
    for (int w : weights) b |= b << w;  // 等号右边仍是加入 w 之前的状态。
    return b;
}
