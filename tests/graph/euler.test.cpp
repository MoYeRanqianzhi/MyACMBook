#include "../prelude.h"
#include "../../code/graph/euler.cpp"

int main() {
    mt19937 rng(94723);
    for (int z = 0; z < 450; ++z) {
        int n = 1 + rng() % 5, m = rng() % 8;
        bool dir = rng() % 2;
        vector<pii> e;
        for (int i = 0; i < m; ++i)
            e.emplace_back(rng() % n, rng() % n);
        auto brute = [&](auto &&self, int u, int mask) -> bool {
            if (mask == (1 << m) - 1)
                return true;
            for (int i = 0; i < m; ++i)
                if (!(mask >> i & 1)) {
                    auto [a, b] = e[i];
                    if (u == a && self(self, b, mask | 1 << i))
                        return true;
                    if (!dir && u == b && self(self, a, mask | 1 << i))
                        return true;
                }
            return false;
        };
        bool ok = false;
        for (int u = 0; u < n; ++u)
            ok |= brute(brute, u, 0);
        auto p = euler(n, e, dir);
        assert(bool(p) == ok);
        if (p) {
            assert(sz(*p) == m + 1);
            multiset<pii> s;
            for (auto [u, v] : e)
                s.insert(dir ? pii(u, v) : pii(min(u, v), max(u, v)));
            for (int i = 0; i < m; ++i) {
                int u = (*p)[i], v = (*p)[i + 1];
                auto it = s.find(dir ? pii(u, v) : pii(min(u, v), max(u, v)));
                assert(it != s.end());
                s.erase(it);
            }
        }
    }
}
