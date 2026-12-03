struct ACAM {
    vector<array<int, 26>> nx{{}};
    vector<int> fail{0}, order;
    int add(const string& s) {
        int u = 0;
        for (char ch : s) {
            int c = ch - 'a';
            if (!nx[u][c]) nx[u][c] = nx.size(), nx.push_back({}), fail.push_back(0);
            u = nx[u][c];
        }
        return u;
    }
    void build() {
        queue<int> q;
        for (int c = 0; c < 26; c++)
            if (nx[0][c]) q.push(nx[0][c]);
        while (!q.empty()) {
            int u = q.front();
            q.pop(), order.push_back(u);
            for (int c = 0; c < 26; c++) {
                int& v = nx[u][c];
                if (v) fail[v] = nx[fail[u]][c], q.push(v);
                else v = nx[fail[u]][c];
            }
        }
    }
};
// 用法：统计每个模式串在文本中出现的次数
//   vector<int> cnt(ac.nx.size());
//   int u = 0;
//   for (char ch : text) cnt[u = ac.nx[u][ch - 'a']]++;
//   for (int i = ac.order.size() - 1; i >= 0; i--)
//       cnt[ac.fail[ac.order[i]]] += cnt[ac.order[i]];
//   第 i 个模式串的答案 = cnt[end[i]]
