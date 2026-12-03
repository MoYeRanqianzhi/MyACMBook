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

ll exgcd(ll a, ll b, ll& x, ll& y) {  // 返回 gcd(a, b)，同时求出 ax + by = gcd 的一组解
    if (!b) return x = 1, y = 0, a;
    ll d = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return d;
}
ll invMod(ll a, ll m) {  // a 在模 m 下的逆元，不存在返回 -1
    ll x, y;
    a %= m;
    if (a < 0) a += m;
    if (exgcd(a, m, x, y) != 1) return -1;
    return x < 0 ? x + m : x % m;
}

int main() {
    int t; cin >> t;
    while (t--) {
        ll n, s, k; cin >> n >> s >> k;
        ll g = gcd(k, n);
        if (s % g) cout << -1 << '\n';
        else cout << (n - s) / g * invMod(k / g, n / g) % (n / g) << '\n';
    }
    return 0;
}
