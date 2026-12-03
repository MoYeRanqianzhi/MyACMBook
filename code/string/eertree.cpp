struct Eertree {
    struct Node {
        int len, link;
        array<int, 26> nx{};
    };
    vector<Node> t{{-1, 0}, {0, 0}};
    string s;
    int last = 1;
    // 当前字符在下标 i。沿 link 找一个回文后缀，使它左边紧挨着的字符也是 s[i]。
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
            // 单个字母的最长真回文后缀是空串，即结点 1。更长的新回文，
            // 从 u 的 link 开始再找一个两侧能添上 c 的回文后缀。
            int link = len == 1 ? 1 : t[fit(t[u].link, i)].nx[c];
            t[u].nx[c] = t.size();
            t.push_back({len, link});
        }
        return last = t[u].nx[c];
    }
};
