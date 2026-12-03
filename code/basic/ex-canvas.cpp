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
    vector<int> l(n), r(n), count(n), added;
    for (int i = 0; i < n; ++i) cin >> l[i] >> r[i];
    int p; cin >> p;
    vector<int> old(p);
    for (int& x : old) cin >> x;
    for (int i = 0; i < n; ++i) {
        count[i] = upper_bound(all(old), r[i]) - lower_bound(all(old), l[i]);
        if (count[i] > 2) { cout << "impossible\n"; return 0; }
    }
    for (int i = 1; i < n; ++i) {
        if (r[i - 1] != l[i] || binary_search(all(old), l[i])) continue;
        if (count[i - 1] < 2 && count[i] < 2) {
            added.push_back(l[i]); ++count[i - 1]; ++count[i];
        }
    }
    for (int i = 0; i < n; ++i) {
        // 只在内部补点，不会改变相邻画布上的夹子数。
        for (int x = l[i] + 1; count[i] < 2; ++x) {
            if (binary_search(all(old), x)) continue;
            added.push_back(x); ++count[i];
        }
    }
    cout << sz(added) << '\n';
    for (int x : added) cout << x << ' ';
    cout << '\n';
    return 0;
}
