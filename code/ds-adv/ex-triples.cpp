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
    vector<int> a(n), cnt(200001), order(q), l(q), r(q);
    for (int& x : a) cin >> x;
    for (int i = 0; i < q; ++i) cin >> l[i] >> r[i], --l[i];
    int b = max(1, int(n / sqrt(q)));
    iota(all(order), 0);
    sort(all(order), [&](int i, int j) {
        int x = l[i] / b, y = l[j] / b;
        if (x != y) return x < y;
        return x % 2 ? r[i] > r[j] : r[i] < r[j];
    });
    ll sum = 0; vector<ll> ans(q);
    auto add = [&](int x) { ll c = cnt[x]++; sum += c * (c - 1) / 2; };
    auto del = [&](int x) { ll c = --cnt[x]; sum -= c * (c - 1) / 2; };
    int L = 0, R = 0;  // 窗口是左闭右开的 [L, R)。先扩大再缩小，就不会删除窗口外的数
    for (int i : order) {
        while (L > l[i]) add(a[--L]);
        while (R < r[i]) add(a[R++]);
        while (L < l[i]) del(a[L++]);
        while (R > r[i]) del(a[--R]);
        ans[i] = sum;
    }
    for (ll x : ans) cout << x << '\n';
    return 0;
}
