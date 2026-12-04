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

void solve() {
    int n, m;
    cin >> n;
    vector<ll> cost(n + 2), f(n + 2);
    for (int i = 1; i <= n; ++i) cin >> cost[i];
    cin >> m;
    vector<int> left(n + 1);
    while (m--) {
        int l, r;
        cin >> l >> r;
        left[r] = max(left[r], l);
    }
    deque<int> q{0};
    int bound = 0;
    for (int i = 1; i <= n + 1; ++i) {
        // 在 i 建站能满足右端点为 i 的需求，它还不能约束上一站。
        bound = max(bound, left[i - 1]);
        while (q.front() < bound) q.pop_front();
        f[i] = f[q.front()] + cost[i];
        while (!q.empty() && f[q.back()] >= f[i]) q.pop_back();
        q.push_back(i);
    }
    cout << f[n + 1] << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
