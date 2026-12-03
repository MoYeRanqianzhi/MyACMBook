// 先抄 SAM。从根出发把原串读一遍，每读完一个前缀，就在到达的状态上记一次结束位置。
vector<int> samCounts(const SAM& a, const string& s) {
    int m = sz(a.t), n = sz(s);
    vector<int> cnt(m), freq(n + 1), order(m);
    for (int u = 0; char ch : s) {
        u = a.t[u].nx[ch - 'a'];
        cnt[u]++;
    }
    for (auto& v : a.t) freq[v.len]++;
    partial_sum(all(freq), freq.begin());
    for (int u = 0; u < m; u++) order[--freq[a.t[u].len]] = u;
    // link 指向更短的串。按长度从长到短累加，轮到 u 时，子树里的结束位置都已加完。
    for (int i = m - 1; i > 0; i--) {
        int u = order[i];
        cnt[a.t[u].link] += cnt[u];
    }
    return cnt;
}

int samLcs(const SAM& a, const string& b) {
    int u = 0, len = 0, best = 0;
    for (char ch : b) {
        int c = ch - 'a';
        // 没有这条边就缩短当前后缀，直到能接上 ch，或回到根。
        while (u && !a.t[u].nx[c]) {
            u = a.t[u].link;
            len = a.t[u].len;
        }
        if (a.t[u].nx[c]) u = a.t[u].nx[c], len++;
        else len = 0;
        best = max(best, len);
    }
    return best;
}
