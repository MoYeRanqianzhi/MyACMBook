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
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n;
    map<int,int> first;
    vector<vector<pii>> adj(n);
    for (int i = 0; i < n; i++) {
        int m; cin >> m;
        while (m--) {
            int x; cin >> x;
            auto [it, fresh] = first.emplace(x,i);
            if (fresh) continue;
            // 数字 x 之前出现过：第 i 个人只连到最早拥有 x 的人，不和其他人两两连边。
            int j = it->second;
            adj[i].emplace_back(j,x);
            adj[j].emplace_back(i,x);
        }
    }
    vector<int> seen(n), q{0};
    vector<array<int,3>> ans;
    seen[0] = 1;
    for (int k = 0; k < sz(q); k++) {
        int i = q[k];
        for (auto [j,x] : adj[i]) if (!seen[j]) {
            seen[j] = 1; q.push_back(j);
            ans.push_back({i+1,j+1,x});
        }
    }
    if (sz(q) < n) cout << "impossible\n";
    else for (auto [a,b,x] : ans) cout << a << ' ' << b << ' ' << x << '\n';
    return 0;
}
