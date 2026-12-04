#include "../prelude.h"
#include "../../code/graph-adv/mcmf.cpp"
#include "../../code/graph-adv/potential-flow.cpp"

int main() {
    mt19937 rng(13102); using P=pair<ll,ll>;
    MCMF big(2); big.add(0,1,2000000000,3); assert(potentialFlow(big,0,1)==P(2000000000,6000000000LL));
    {
        MCMF path(3); path.add(0,1,1,2000000000); path.add(1,2,1,2000000000);
        assert(potentialFlow(path,0,2)==P(1,4000000000LL));
    }
    {
        MCMF f(2); f.add(0,1,1,-1); f.add(0,1,1,LLONG_MAX-1);
        assert(potentialFlow(f,0,1)==P(2,LLONG_MAX-2));
    }
    {
        // 第一条最短路 0-1-2-3 占住了边 1-2，第二条要沿它的反向边退回去。
        MCMF f(4); f.add(0,1,1,1); f.add(1,2,1,1); f.add(2,3,1,1);
        f.add(0,2,1,3); f.add(1,3,1,3);
        assert(potentialFlow(f,0,3)==P(2,8));
    }
    for (int rep=0;rep<350;++rep) {
        int n=2+rng()%4; MCMF f(n); vector<int> h(n), bal(n);
        for (int& x:h) x=int(rng()%7)-3;
        vector<array<int,4>> e(rng()%8);
        for (auto& [u,v,cap,c]:e) {
            u=rng()%n;v=rng()%n;cap=rng()%3;c=int(rng()%4)+h[v]-h[u];
            f.add(u,v,cap,c);
        }
        P best(0,0);
        auto search=[&](auto&& self,int i,ll cost)->void {
            if (i==sz(e)) {
                for (int u=1;u<n-1;++u) if (bal[u]) return;
                if (-bal[0]>best.first || (-bal[0]==best.first && cost<best.second))
                    best={-bal[0],cost};
                return;
            }
            auto [u,v,cap,c]=e[i];
            for (int x=0;x<=cap;++x) {
                bal[u]-=x;bal[v]+=x;self(self,i+1,cost+x*c);bal[v]-=x;bal[u]+=x;
            }
        };
        search(search,0,0); assert(potentialFlow(f,0,n-1)==best);
    }
}
