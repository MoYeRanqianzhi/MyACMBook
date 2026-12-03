struct SAM {
    struct Node {
        int len = 0, link = -1;
        array<int, 26> nx{};
    };
    vector<Node> t{Node()};
    int last = 0;
    void extend(int c) {
        int cur = t.size();
        t.push_back(Node());
        t[cur].len = t[last].len + 1;
        int p = last;
        while (p != -1 && !t[p].nx[c]) t[p].nx[c] = cur, p = t[p].link;
        if (p == -1) {
            t[cur].link = 0;
        } else {
            int q = t[p].nx[c];
            if (t[p].len + 1 == t[q].len) {
                t[cur].link = q;
            } else {
                Node clone = t[q];
                clone.len = t[p].len + 1;
                int cl = t.size();
                t.push_back(clone);
                while (p != -1 && t[p].nx[c] == q) t[p].nx[c] = cl, p = t[p].link;
                t[q].link = t[cur].link = cl;
            }
        }
        last = cur;
    }
};
