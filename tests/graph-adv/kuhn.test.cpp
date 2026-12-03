#include "../prelude.h"
#include "../../code/graph-adv/kuhn.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

int main() {
    for (int r = 0; r < 200; r++) {
        int nl = rnd(0, 8), nr = rnd(0, 8);
        vector<vector<int>> g(nl);
        for (int e = nl && nr ? rnd(0, 30) : 0; e--;)
            g[rnd(0, nl - 1)].push_back(rnd(0, nr - 1));
        // 枚举跳过左点和为左点匹配每个可用右点。
        auto brute = [&](auto&& self, int u, int used) -> int {
            if (u == nl) return 0;
            int best = self(self, u + 1, used);
            for (int v : g[u])
                if (!(used >> v & 1)) best = max(best, 1 + self(self, u + 1, used | (1 << v)));
            return best;
        };
        Kuhn k(g, nr);
        int got = k.run(), used = 0;
        assert(got == brute(brute, 0, 0));
        for (int u = 0; u < nl; u++) {
            int v = k.matchL[u];
            if (v == -1) continue;
            assert(find(g[u].begin(), g[u].end(), v) != g[u].end());
            assert(k.matchR[v] == u && !(used >> v & 1));
            used |= 1 << v;
        }
        assert(__builtin_popcount(used) == got);
    }
}
