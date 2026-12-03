#include "../prelude.h"
#include "../../code/dp/tsp.cpp"

int main() {
    mt19937 g(908);
    for (int t=0;t<160;++t) {
        int n=1+g()%8; vector w(n,vector<ll>(n));
        for (auto& row:w) for (auto& x:row) x=g()%4 ? int(g()%12)-4 : LINF;
        vector<int> p(n-1); iota(all(p),1); ll best=n==1 ? 0 : LINF;
        if (n>1) do {
            int u=0; ll sum=0; bool ok=true;
            for (int v:p) { if (w[u][v]==LINF) ok=false; else sum+=w[u][v]; u=v; }
            if (ok && w[u][0]!=LINF) best=min(best,sum+w[u][0]);
        } while (next_permutation(all(p)));
        assert(tsp(w)==best);
    }
}
