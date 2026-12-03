// 把 0 到 n-1 洗牌，取前 k 项：等概率无放回抽样。
vector<int> sampleIds(int n, int k, mt19937& rng) {
    vector<int> ids(n);
    iota(all(ids), 0);
    shuffle(all(ids), rng);
    ids.resize(k);
    return ids;
}
