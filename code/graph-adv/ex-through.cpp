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
    int n,m,a,b,c; cin >> n >> m >> a >> b >> c; --a; --b; --c;
    int s=b+n,t=2*n; vector<vector<int>> g(t+1); vector<int> to,cap;
    auto add = [&](int u,int v) {
        g[u].push_back(sz(to)); to.push_back(v); cap.push_back(1);
        g[v].push_back(sz(to)); to.push_back(u); cap.push_back(0);
    };
    for (int i=0; i<n; ++i) add(i,i+n);  // 入点到出点容量为 1，每个点最多经过一次
    for (int i=0; i<m; ++i) {
        int u,v; cin >> u >> v; --u; --v; add(u+n,v); add(v+n,u);
    }
    add(a+n,t); add(c+n,t);
    int flow=0;
    while (flow<2) {
        vector<int> pre(t+1,-1),q{s}; pre[s]=-2;
        for (int i=0; i<sz(q) && pre[t]==-1; ++i) for (int id : g[q[i]]) {
            int v=to[id]; if (!cap[id] || pre[v]!=-1) continue;
            pre[v]=id; q.push_back(v);
        }
        if (pre[t]<0) break;
        for (int v=t; v!=s;) {
            int id=pre[v]; --cap[id]; ++cap[id^1]; v=to[id^1];
        }
        ++flow;
    }
    cout << (flow==2 ? "Yes" : "No") << '\n';
    return 0;
}
