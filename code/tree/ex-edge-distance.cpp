#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
#define all(x) (x).begin(), (x).end()
#define sz(x) int((x).size())

const int INF = 0x3f3f3f3f;
const ll LINF = 0x3f3f3f3f3f3f3f3fLL;
const int MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin >> n; vector<vector<pii>> g(n); vector<ll> w(n);
    for (int id=1; id<n; ++id) {
        int u,v; cin >> u >> v >> w[id]; --u; --v;
        g[u].push_back({v,id}); g[v].push_back({u,id});
    }
    vector<int> par(n,-1), size(n,1), tin(n), order, child(n), dep(n), stk{0};
    while (!stk.empty()) {
        int u=stk.back(); stk.pop_back(); tin[u]=sz(order); order.push_back(u);
        for (auto [v,id] : g[u]) if (v!=par[u]) {
            par[v]=u; child[id]=v; dep[v]=dep[u]+1; stk.push_back(v);
        }
    }
    for (int i=n-1; i>0; --i) size[par[order[i]]]+=size[order[i]];
    int k=bit_width(unsigned(n)); vector<vector<int>> up(k,par); up[0][0]=0;
    for (int j=1; j<k; ++j) for (int u=0; u<n; ++u) up[j][u]=up[j-1][up[j-1][u]];
    auto lca = [&](int a,int b) {
        if (dep[a]<dep[b]) swap(a,b);
        int d=dep[a]-dep[b];
        for (int j=0; j<k; ++j) if (d>>j&1) a=up[j][a];
        if (a==b) return a;
        for (int j=k-1; j>=0; --j) if (up[j][a]!=up[j][b]) a=up[j][a], b=up[j][b];
        return par[a];
    };
    vector<ll> bit(n+1);
    auto add = [&](int p,ll v) { for (++p; p<=n; p+=p&-p) bit[p]+=v; };
    auto dist = [&](int u) {
        ll s=0; for (int p=tin[u]+1; p; p-=p&-p) s+=bit[p]; return s;
    };
    auto change = [&](int id,ll d) {  // 子树内每个点到根的路径都经过这条边
        int v=child[id]; add(tin[v],d); add(tin[v]+size[v],-d);
    };
    for (int id=1; id<n; ++id) change(id,w[id]);
    int q; cin >> q;
    while (q--) {
        int op,u,v; cin >> op >> u >> v;
        if (op==1) { change(u,v-w[u]); w[u]=v; }
        else { --u; --v; cout << dist(u)+dist(v)-2*dist(lca(u,v)) << '\n'; }
    }
    return 0;
}
