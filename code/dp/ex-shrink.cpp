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
    vector one(n, vector<int>(n + 1));
    for (int i = 0; i < n; ++i) cin >> one[i][i + 1];
    for (int len = 2; len <= n; ++len) for (int l = 0; l + len <= n; ++l) {
        int r = l + len;
        for (int k = l + 1; k < r; ++k) {
            if (one[l][k] && one[l][k] == one[k][r]) {
                one[l][r] = one[l][k] + 1; break;
            }
        }
    }
    vector<int> f(n + 1, n); f[0] = 0;
    for (int r = 1; r <= n; ++r) for (int l = 0; l < r; ++l)
        if (one[l][r]) f[r] = min(f[r], f[l] + 1);
    cout << f[n] << '\n';
    return 0;
}
