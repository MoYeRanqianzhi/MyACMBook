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
    int n, q; cin >> n >> q;
    vector<int> a(n + 1), last(n + 1), bit(n + 1), ans(q);
    vector<vector<pii>> ask(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 0; i < q; ++i) {
        int l, r; cin >> l >> r; ask[r].push_back({l, i});
    }
    auto add = [&](int i, int d) {
        for (; i <= n; i += i & -i) bit[i] += d;
    };
    auto sum = [&](int i) {
        int s = 0; for (; i; i -= i & -i) s += bit[i]; return s;
    };
    for (int r = 1; r <= n; ++r) {
        int x = a[r];
        if (last[x]) add(last[x], -1);  // 撤去旧记号，每种颜色只在最右边留一个记号
        add(r, 1); last[x] = r;
        for (auto [l, id] : ask[r]) ans[id] = sum(r) - sum(l - 1);
    }
    for (int x : ans) cout << x << '\n';
    return 0;
}
