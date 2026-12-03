struct Trie {
    vector<array<int, 26>> nx{{}};
    vector<int> cnt{0}, pre{0};
    void insert(const string& s) {
        int u = 0;
        pre[0]++;
        for (char ch : s) {
            int c = ch - 'a';
            if (!nx[u][c])
                nx[u][c] = nx.size(), nx.push_back({}),
                cnt.push_back(0), pre.push_back(0);
            u = nx[u][c], pre[u]++;
        }
        cnt[u]++;
    }
    int find(const string& s) const {
        int u = 0;
        for (char ch : s)
            if (!(u = nx[u][ch - 'a'])) return -1;
        return u;
    }
    int count(const string& s) const {
        int u = find(s);
        return u < 0 ? 0 : cnt[u];
    }
    int prefix(const string& s) const {
        int u = find(s);
        return u < 0 ? 0 : pre[u];
    }
};
