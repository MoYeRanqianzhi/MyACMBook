#include "../prelude.h"
#include "../../code/ds/dsu.cpp"
#include "../../code/tree/lca.cpp"
#include "../../code/graph/kruskal-tree.cpp"

int main() {
    mt19937 rng(13802);
    {
        KruskalTree k(2, {{3000000000LL,0,1}}); LCA t(k.child,k.root);
        assert(k.component(0,2999999999LL,t)==0 && k.weight[t.lca(0,1)]==3000000000LL);
        // 虚根也要有 weight 和 leaves 两项，不能越界。
        assert(sz(k.weight)==sz(k.child) && sz(k.leaves)==sz(k.child));
        assert(k.weight[k.root]==LLONG_MAX && k.leaves[k.root]==2);
    }
    for (int rep=0; rep<250; ++rep) {
        int n=1+rng()%9; vector<tuple<ll,int,int>> edges;
        for (int i=rng()%19; i--; ) edges.emplace_back(int(rng()%5)-2,rng()%n,rng()%n);
        KruskalTree k(n,edges); LCA t(k.child,k.root);
        for (int w=-3; w<=3; ++w) for (int s=0; s<n; ++s) {
            vector<int> todo{s}, seen(n); seen[s]=1;
            for (int i=0;i<sz(todo);++i) for (auto [c,u,v]:edges) if (c<=w) {
                if (todo[i]==v) swap(u,v);
                if (todo[i]==u && !seen[v]) {seen[v]=1; todo.push_back(v);}
            }
            int p=k.component(s,w,t); assert(k.leaves[p]==sz(todo));
            for (int v=0;v<n;++v) {
                assert((k.component(v,w,t)==p)==bool(seen[v]));
                int a=t.lca(s,v);
                if (v!=s) assert((a!=k.root && k.weight[a]<=w)==bool(seen[v]));
            }
        }
    }
}
