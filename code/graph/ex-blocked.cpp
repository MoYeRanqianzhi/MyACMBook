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
    int n,m; cin >> n >> m;
    vector<vector<pii>> g(n); vector<int> from(m), pre(n,-1);
    for (int i=0; i<m; ++i) {
        int u,v; cin >> u >> v; --u; --v; from[i]=u; g[u].push_back({v,i});
    }
    auto search = [&](int skip, bool record) {
        vector<int> q{0}, d(n,-1); d[0]=0;
        for (int j=0; j<sz(q); ++j) for (auto [v,id] : g[q[j]]) {
            if (id==skip || d[v]>=0) continue;
            d[v]=d[q[j]]+1; q.push_back(v);
            if (record) pre[v]=id;
        }
        return d.back();
    };
    int best=search(-1,true); vector<int> ans(m,best);
    if (best!=-1) for (int v=n-1; v; v=from[pre[v]]) {
        ans[pre[v]]=search(pre[v],false);  // 传 false 不改 pre，循环还要沿它往回走
    }
    for (int d : ans) cout << d << '\n';
    return 0;
}
