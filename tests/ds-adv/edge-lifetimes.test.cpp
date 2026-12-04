#include "../prelude.h"
#include "../../code/ds/rollback-dsu.cpp"
#include "../../code/ds-adv/edge-lifetimes.cpp"

int main() {
    mt19937 rng(13702);
    assert((timeConnect(2, {{0,2,1,2},{1,3,1,2}}, vector<pii>(4,{1,2}))
            == vector<bool>{1,1,1,0}));
    for (int rep = 0; rep < 400; ++rep) {
        int n = 1+rng()%8, q = rng()%17;
        vector<pii> ask(q); vector<array<int,4>> life(rng()%35);
        for (auto& [l,r,u,v] : life) {
            l=rng()%(q+1); r=rng()%(q+1); if (l>r) swap(l,r);
            u=1+rng()%n; v=1+rng()%n;
        }
        vector<bool> expected;
        for (int t=0; t<q; ++t) {
            auto& [s,z]=ask[t]; s=1+rng()%n; z=1+rng()%n;
            vector<vector<int>> g(n+1);
            for (auto [l,r,u,v] : life) if (l<=t && t<r) {
                g[u].push_back(v); g[v].push_back(u);
            }
            vector<int> todo{s}; vector<bool> seen(n+1); seen[s]=true;
            for (int i=0; i<sz(todo); ++i) for (int v:g[todo[i]])
                if (!seen[v]) { seen[v]=true; todo.push_back(v); }
            expected.push_back(seen[z]);
        }
        assert(timeConnect(n,life,ask)==expected);
    }
}
