#include "../prelude.h"
#include "../../code/tree/hld.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

vector<vector<int>> randTree(int n) {  // 0..n-1 的随机树
    vector<vector<int>> g(n);
    for (int v = 1; v < n; v++) {
        int u = rnd(0, v - 1);
        g[u].push_back(v), g[v].push_back(u);
    }
    return g;
}
vector<int> parentsOf(const vector<vector<int>>& g, int root, vector<int>& dep) {
    int n = g.size();
    vector<int> par(n, -1), order{root};
    dep.assign(n, 0);
    for (int i = 0; i < (int)order.size(); i++)
        for (int v : g[order[i]])
            if (v != par[order[i]]) {
                par[v] = order[i];
                dep[v] = dep[order[i]] + 1;
                order.push_back(v);
            }
    return par;
}
int naiveLca(int a, int b, const vector<int>& par, const vector<int>& dep) {
    while (dep[a] > dep[b]) a = par[a];
    while (dep[b] > dep[a]) b = par[b];
    while (a != b) a = par[a], b = par[b];
    return a;
}

int main() {
    for (int r = 0; r < 200; r++) {
        int n = rnd(1, 40), root = rnd(0, n - 1);
        auto g = randTree(n);
        vector<int> dep;
        auto par = parentsOf(g, root, dep);
        HLD h(g, root);
        vector<ll> val(n), byPos(n);
        for (int i = 0; i < n; i++) val[i] = rnd(-100, 100), byPos[h.pos[i]] = val[i];
        for (int q = 0; q < 30; q++) {
            int a = rnd(0, n - 1), b = rnd(0, n - 1), c = naiveLca(a, b, par, dep);
            assert(h.lca(a, b) == c);
            ll want = 0;
            for (int x = a; x != c; x = par[x]) want += val[x];
            for (int x = b; x != c; x = par[x]) want += val[x];
            want += val[c];
            ll got = 0;
            for (auto [l, rr] : h.path(a, b))
                for (int i = l; i <= rr; i++) got += byPos[i];
            assert(got == want);
            ll sub = 0;  // 子树和：x 的祖先链上有 a
            for (int x = 0; x < n; x++) {
                int y = x;
                while (y != -1 && y != a) y = par[y];
                if (y == a) sub += val[x];
            }
            assert(accumulate(byPos.begin() + h.pos[a], byPos.begin() + h.pos[a] + h.siz[a], 0LL) == sub);
        }
    }
}
