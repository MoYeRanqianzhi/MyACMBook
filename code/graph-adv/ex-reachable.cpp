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
    int n; cin >> n; vector<int> next(n), deg(n), order, reach(n);
    for (int& v : next) { cin >> v; --v; ++deg[v]; }
    for (int u=0; u<n; ++u) if (!deg[u]) order.push_back(u);
    for (int i=0; i<sz(order); ++i) {
        int v=next[order[i]]; if (!--deg[v]) order.push_back(v);
    }
    for (int u=0; u<n; ++u) if (deg[u] && !reach[u]) {
        vector<int> cycle; int v=u;
        do { cycle.push_back(v); v=next[v]; } while (v!=u);
        for (int x : cycle) reach[x]=sz(cycle);
    }
    for (auto i=order.rbegin(); i!=order.rend(); ++i) reach[*i]=1+reach[next[*i]];
    cout << accumulate(all(reach),0LL) << '\n';
    return 0;
}
