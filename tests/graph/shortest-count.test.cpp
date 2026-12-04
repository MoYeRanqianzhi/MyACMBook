#include "../prelude.h"
#include "../../code/graph/dij.cpp"
#include "../../code/graph/shortest-count.cpp"

int main() {
    mt19937 rng(13801);
    for (int rep=0; rep<300; ++rep) {
        int n=1+rng()%7, s=rng()%n; vector<vector<pair<int,ll>>> g(n);
        for (int j=rng()%17; j--; ) g[rng()%n].emplace_back(rng()%n,1+rng()%4);
        vector<ll> best(n,LLONG_MAX); vector<int> ways(n);
        auto visit=[&](auto&& self,int u,int mask,ll cost)->void {
            if (cost<best[u]) best[u]=cost, ways[u]=0;
            if (cost==best[u]) ++ways[u];
            for (auto [v,w]:g[u]) if (!(mask>>v&1)) self(self,v,mask|(1<<v),cost+w);
        };
        visit(visit,s,1<<s,0); assert(shortestCount(g,s)==ways);
    }
    vector<vector<pair<int,ll>>> g(33);
    for (int i=0;i<32;++i) g[i]={{i+1,2000000000},{i+1,2000000000}};
    assert(shortestCount(g,0).back()==(1LL<<32)%MOD);
}
