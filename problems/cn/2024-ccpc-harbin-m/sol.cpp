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
    ll n;
    cin >> n;
    vector<ll> divs;
    for (ll d = 1; d * d <= n; ++d) {
        if (n % d != 0) continue;
        divs.push_back(d);
        if (d != n / d) divs.push_back(n / d);
    }
    sort(all(divs));
    divs.push_back(n + 1);  // 只是最后一段的右端点，不参与除法。
    ll ans = 0;
    for (int j = 0; j + 1 < sz(divs); ++j) {
        ans += (divs[j + 1] - divs[j]) * (n / divs[j]);
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
