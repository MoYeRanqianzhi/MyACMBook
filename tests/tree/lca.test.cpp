#include "../prelude.h"
#include "../../code/tree/lca.cpp"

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
        LCA t(g, root);
        for (int q = 0; q < 30; q++) {
            int a = rnd(0, n - 1), b = rnd(0, n - 1), c = naiveLca(a, b, par, dep);
            assert(t.lca(a, b) == c);
            assert(t.dist(a, b) == dep[a] + dep[b] - 2 * dep[c]);
            int k = rnd(0, dep[a]), x = a;
            for (int i = 0; i < k; i++) x = par[x];
            assert(t.kth(a, k) == x);
            assert(t.kth(a, dep[a]) == root);
        }
    }
}
