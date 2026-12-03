#include "../prelude.h"
#include "../../code/tree/preorder.cpp"
#include "../../code/tree/tree-id.cpp"

int main() {
    mt19937 rng(94723);
    map<vector<int>, int> ids;
    map<string, int> known;
    map<int, string> back;
    for (int z = 0; z < 350; ++z) {
        int n = 1 + rng() % 16;
        vector<vector<int>> g(n);
        for (int i = 1; i < n; ++i) {
            int p = rng() % i;
            g[i].push_back(p);
            g[p].push_back(i);
        }
        auto canon = [&](auto &&self, int u, int p) -> string {
            vector<string> s;
            for (int v : g[u])
                if (v != p)
                    s.push_back(self(self, v, u));
            sort(all(s));
            string a = "(";
            for (auto x : s)
                a += x;
            return a + ")";
        };
        int r = rng() % n;
        auto str = canon(canon, r, -1);
        int id = treeId(g, r, ids);
        assert(known.emplace(str, id).first->second == id);
        assert(back.emplace(id, str).first->second == str);
    }
}
