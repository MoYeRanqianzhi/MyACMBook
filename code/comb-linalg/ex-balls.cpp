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
    int n, m, k; cin >> n >> m >> k;
    if (n > m + k) { cout << 0 << '\n'; return 0; }
    vector<ll> f(n + m + 1, 1), inv = f;
    for (int i = 1; i <= n + m; i++) f[i] = f[i-1] * i % MOD;
    ll v = f.back(), r = 1;
    for (int e = MOD - 2; e; e >>= 1, v = v * v % MOD) if (e & 1) r = r * v % MOD;
    inv.back() = r;
    for (int i = n + m; i; i--) inv[i-1] = inv[i] * i % MOD;
    auto choose = [&](int j) -> ll {
        if (j < 0 || j > n + m) return 0;
        return f.back() * inv[j] % MOD * inv[n+m-j] % MOD;
    };
    cout << (choose(n) - choose(n-k-1) + MOD) % MOD << '\n';
    return 0;
}
