#include "../prelude.h"
#include "../../code/graph-adv/cuts.cpp"

int main() {
    mt19937 rng(94723);
    for (int z = 0; z < 300; ++z) {
        int n = 1 + rng() % 8;
        vector<pii> e;
        if (n > 1)
            for (int j = rng() % 18; j--;) {
                int u = rng() % n, v = (u + 1 + rng() % (n - 1)) % n;
                e.emplace_back(u, v);
            }
        Cuts c(n, e);
        auto parts = [&](int vertex, int edge) {
            vector<int> comp(n, -1);
            int k = 0;
            for (int i = 0; i < n; ++i)
                if (i != vertex && comp[i] < 0) {
                    vector<int> q{i};
                    comp[i] = k++;
                    for (int j = 0; j < sz(q); ++j)
                        for (int id = 0; id < sz(e); ++id)
                            if (id != edge) {
                                auto [a, b] = e[id];
                                if (b == q[j])
                                    swap(a, b);
                                if (a == q[j] && b != vertex && comp[b] < 0)
                                    comp[b] = comp[a], q.push_back(b);
                            }
                }
            return pair{k, comp};
        };
        auto [base, orig] = parts(-1, -1);
        vector<vector<int>> vdel, edel;
        for (int x = 0; x < n; ++x) {
            auto [k, id] = parts(x, -1);
            assert(bool(c.cut[x]) == (k > base));
            vdel.push_back(id);
        }
        for (int i = 0; i < sz(e); ++i) {
            auto [k, id] = parts(-1, i);
            assert(bool(c.bridge[i]) == (k > base));
            edel.push_back(id);
        }
        set<int> actual;
        for (auto block : c.blocks) {
            int mask = 0;
            for (int u : block) {
                assert(!(mask >> u & 1));
                mask |= 1 << u;
            }
            assert(actual.insert(mask).second);
        }
        vector<int> good;
        for (int mask = 1; mask < (1 << n); ++mask) {
            bool ok = true;
            for (int u = 0; u < n; ++u)
                if (mask >> u & 1)
                    for (int v = 0; v < u; ++v)
                        if (mask >> v & 1) {
                            ok &= orig[u] == orig[v];
                            for (int x = 0; x < n; ++x)
                                if (x != u && x != v)
                                    ok &= vdel[x][u] == vdel[x][v];
                        }
            if (ok)
                good.push_back(mask);
        }
        set<int> maximal;
        for (int a : good) {
            bool max = true;
            for (int b : good)
                if (a != b && (a & b) == a)
                    max = false;
            if (max)
                maximal.insert(a);
        }
        assert(actual == maximal);
        for (int u = 0; u < n; ++u)
            for (int v = 0; v < n; ++v) {
                bool ok = orig[u] == orig[v];
                for (auto &s : edel)
                    ok &= s[u] == s[v];
                assert(ok == (c.comp[u] == c.comp[v]));
            }
    }
}
