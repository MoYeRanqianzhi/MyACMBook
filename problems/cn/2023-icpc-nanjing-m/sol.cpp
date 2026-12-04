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

struct PrefixMax {
    map<int, ll> step;
    ll sum = 0;
    PrefixMax(int n) : step{{0, 0}, {n + 1, LINF}} {}

    void raise(int x, ll h) {
        auto it = prev(step.upper_bound(x));
        if (it->second >= h) return;
        // 在旧段中间插入 x，左半段保持原来的高度。
        if (it->first != x) it = step.emplace_hint(next(it), x, it->second);
        auto j = next(it);
        sum += (h - it->second) * (j->first - x);
        it->second = h;
        while (j->second <= h) {
            // 右边原有的整段并入新段；相等时面积不变，分界仍要删。
            sum += (h - j->second) * (next(j)->first - j->first);
            j = step.erase(j);
        }
    }
};

void solve() {
    int n, q;
    cin >> n;
    vector<ll> a(n + 1);
    PrefixMax left(n), right(n);
    ll total = 0, high = 0;
    auto add = [&](int x, ll v) {
        a[x] += v;
        total += v;
        high = max(high, a[x]);
        left.raise(x, a[x]);
        right.raise(n + 1 - x, a[x]);
    };
    for (int i = 1; i <= n; ++i) {
        int v;
        cin >> v;
        add(i, v);
    }
    cin >> q;
    while (q--) {
        int x, v;
        cin >> x >> v;
        add(x, v);
        cout << left.sum + right.sum - high * n - total << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
