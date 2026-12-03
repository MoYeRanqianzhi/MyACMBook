// 边从当前局面指向一步可达的局面；顶点已按拓扑序编号。
vector<int> grundy(const vector<vector<int>>& moves) {
    vector<int> sg(sz(moves));
    for (int i = sz(moves) - 1; i >= 0; i--) {
        int d = sz(moves[i]); vector<bool> seen(d + 1);
        for (int j : moves[i]) if (sg[j] <= d) seen[sg[j]] = true;
        while (seen[sg[i]]) ++sg[i];  // d 个后继最多占掉 d 个不同的值
    }
    return sg;
}
