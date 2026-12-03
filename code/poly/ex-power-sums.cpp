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

ll qpow(ll a, ll b, ll mod = MOD) {
    ll r = 1;
    for (a %= mod; b; b >>= 1, a = a * a % mod)
        if (b & 1) r = r * a % mod;
    return r;
}

ll interpolate(const vector<ll>& y, ll x) {
    int d = sz(y)-1; x %= MOD; if (x < 0) x += MOD;
    if (x <= d) return y[x];
    vector<ll> pre(d+2,1), inv(d+1,1);
    for (int i = 0; i <= d; i++) pre[i+1] = pre[i]*(x-i) % MOD;
    for (int i = 1; i <= d; i++) inv[i] = inv[i-1]*i % MOD;
    inv[d] = qpow(inv[d],MOD-2);
    for (int i = d; i; i--) inv[i-1] = inv[i]*i % MOD;
    ll suf = 1, ans = 0;
    for (int i = d; i >= 0; i--) {
        ll term = y[i]*pre[i] % MOD * suf % MOD * inv[i] % MOD * inv[d-i] % MOD;
        ans = (ans + ((d-i)%2 ? -term : term)) % MOD;
        suf = suf*(x-i) % MOD;
    }
    return (ans+MOD) % MOD;
}

int main() {
    ll n; int m, k; cin >> n >> m >> k;
    int d = m+k; vector<ll> y(d+1);
    for (int i = 1; i <= d; i++) y[i] = qpow(i,k);
    for (int j = 0; j < m; j++) for (int i = 1; i <= d; i++) {
        y[i] += y[i-1]; if (y[i] >= MOD) y[i] -= MOD;
    }
    cout << interpolate(y,n) << '\n';
    return 0;
}
