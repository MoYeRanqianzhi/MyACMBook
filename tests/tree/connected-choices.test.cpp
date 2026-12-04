#include "../prelude.h"
#include "../../code/tree/preorder.cpp"
#include "../../code/tree/connected-choices.cpp"

int main() {
    mt19937 rng(13903);
    for (int rep=0;rep<220;++rep) {
        int n=1+rng()%10, mod=1+rng()%17; vector<vector<int>> g(n);
        for (int v=1;v<n;++v) {int u=rng()%v;g[u].push_back(v);g[v].push_back(u);}
        vector<ll> a(n);
        for (int m=1;m<(1<<n);++m) {
            int edges=0;
            for (int u=0;u<n;++u) if (m>>u&1) for (int v:g[u]) edges+=u<v && (m>>v&1);
            if (edges+1==popcount(unsigned(m)))
                for (int u=0;u<n;++u) if (m>>u&1) a[u]=(a[u]+1)%mod;
        }
        assert(connectedChoices(g,mod)==a);
    }
    // 模数接近 INT_MAX，邻接表打乱顺序；对每个根各做一遍树形 DP 作为对照。
    for (int rep=0;rep<150;++rep) {
        int n=1+rng()%90, mod=rep%2 ? INT_MAX-int(rng()%1000) : 1+int(rng()%INT_MAX);
        vector<vector<int>> g(n);
        // 一半的树只往前四个点上挂，计数远超 2^63，不逐步取模就会溢出。
        for (int v=1;v<n;++v) {
            int u=rng()%(rep%4<2 ? v : min(v,4)); g[u].push_back(v); g[v].push_back(u);
        }
        for (auto& adj:g) shuffle(all(adj),rng);
        vector<ll> want(n);
        for (int r=0;r<n;++r) {
            auto dp=[&](auto&& self,int u,int p)->ll {
                ll x=1;
                for (int v:g[u]) if (v!=p) x=x*(1+self(self,v,u))%mod;
                return x;
            };
            want[r]=dp(dp,r,-1);
        }
        assert(connectedChoices(g,mod)==want);
    }
    vector<vector<int>> g(35);
    for (int i=1;i<35;++i) g[0].push_back(i),g[i].push_back(0);
    assert(connectedChoices(g,INT_MAX)[0]==(1LL<<34)%INT_MAX);
    // 两侧各有 16 片叶子，根处需要乘两个大因子。
    g.assign(35,{});
    for (int v=1;v<35;++v) {
        int u=v<=2 ? 0 : v<=18 ? 1 : 2; g[u].push_back(v); g[v].push_back(u);
    }
    assert(connectedChoices(g,INT_MAX)[0]==65537LL*65537%INT_MAX);
    // 大乘积要通过一条边传出去，不能只检查根的整段前缀积。
    {
        vector<vector<int>> broom(33);
        for (int v=1;v<33;++v) {
            int u=v==1 ? 0 : 1; broom[u].push_back(v); broom[v].push_back(u);
        }
        assert(connectedChoices(broom,INT_MAX)[0]==(1+(1LL<<31))%INT_MAX);
    }
    // 调换邻接表顺序，让两个大因子分别落在后缀中和切口两边。
    for (vector<int> order : {vector<int>{3,1,2},vector<int>{1,3,2}}) {
        vector<vector<int>> fan(36); fan[0]=order;
        for (int v:order) fan[v].push_back(0);
        for (int v=4;v<36;++v) {
            int u=v<20 ? 1 : 2; fan[u].push_back(v); fan[v].push_back(u);
        }
        assert(connectedChoices(fan,INT_MAX)[3]==(1+65537LL*65537)%INT_MAX);
    }
}
