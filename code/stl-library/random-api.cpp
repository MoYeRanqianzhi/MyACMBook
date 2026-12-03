// 把编号 0 到 n-1 随机打乱后取前 k 个，相当于等概率地不放回抽取 k 个编号。
vector<int> sampleIds(int n, int k, mt19937& rng) {
    vector<int> ids(n);
    iota(all(ids), 0);
    shuffle(all(ids), rng);
    ids.resize(k);
    return ids;
}
