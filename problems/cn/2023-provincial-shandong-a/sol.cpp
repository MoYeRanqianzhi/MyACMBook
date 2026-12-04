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
    int n;
    ll k;
    cin >> n >> k;
    vector<pii> orders(n);
    for (auto& [day, count] : orders) cin >> day >> count;
    sort(all(orders));
    ll need = 0;
    for (auto [day, count] : orders) {
        need += count;
        // 当天的生产先于交货，所以第 day 天也计入总产量。
        if (need > k * day) {
            cout << "No\n";
            return;
        }
    }
    cout << "Yes\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
