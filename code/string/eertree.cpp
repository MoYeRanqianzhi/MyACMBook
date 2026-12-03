struct Eertree {
    struct Node {
        int len, link;
        array<int, 26> nx{};
    };
    vector<Node> t{{-1, 0}, {0, 0}};
    string s;
    int last = 1;
    // 当前字符在 i。沿 link 找左侧恰好也是 s[i] 的回文后缀。
    int fit(int u, int i) const {
        while (i - 1 - t[u].len < 0 || s[i - 1 - t[u].len] != s[i]) u = t[u].link;
        return u;
    }
    int add(char ch) {
        int i = sz(s), c = ch - 'a';
        s += ch;
        int u = fit(last, i);
        if (!t[u].nx[c]) {
            int len = t[u].len + 2;
            // 单字母的真回文后缀为空串；更长的回文可从内部回文的 link 继续找。
            int link = len == 1 ? 1 : t[fit(t[u].link, i)].nx[c];
            t[u].nx[c] = t.size();
            t.push_back({len, link});
        }
        return last = t[u].nx[c];
    }
};
