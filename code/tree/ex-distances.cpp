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
    int n; cin >> n; vector<vector<int>> g(n);
    for (int i=1; i<n; ++i) {
        int u,v; cin >> u >> v; --u; --v; g[u].push_back(v); g[v].push_back(u);
    }
    vector<int> order{0}, par(n,-1), size(n,1), dep(n); vector<ll> ans(n);
    for (int i=0; i<n; ++i) for (int v : g[order[i]]) if (v!=par[order[i]]) {
        par[v]=order[i]; dep[v]=dep[par[v]]+1; ans[0]+=dep[v]; order.push_back(v);
    }
    for (int i=n-1; i>0; --i) size[par[order[i]]]+=size[order[i]];
    for (int v : order) if (v!=0) ans[v]=ans[par[v]]+n-2*size[v];
    for (ll x : ans) cout << x << '\n';
    return 0;
}
