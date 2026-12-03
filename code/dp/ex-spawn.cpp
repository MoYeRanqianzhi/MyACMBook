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
    int n, k; cin >> n >> k;
    vector<double> p(n), q(n - k + 1);
    for (double& x : p) cin >> x;
    q[0] = double(k) / n;
    for (int d = 0; d < n - k; ++d)
        q[d + 1] = q[d] * (n - k - d) / (n - 1 - d);
    cout << fixed << setprecision(10);
    for (int i = 0; i < n; ++i) {
        double ans = 0;
        for (int d = 0; d <= n - k; ++d) ans += q[d] * p[(i - d + n) % n];
        cout << ans << (i + 1 == n ? '\n' : ' ');
    }
    return 0;
}
