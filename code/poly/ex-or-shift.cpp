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

const int NTT_MOD = 998244353;
ll nttPow(ll a, ll e) {
    ll r = 1;
    for (a %= NTT_MOD; e; e >>= 1, a = a * a % NTT_MOD)
        if (e & 1) r = r * a % NTT_MOD;
    return r;
}
void ntt(vector<int>& a, bool invert) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        ll w = nttPow(3, (NTT_MOD - 1) / len);
        if (invert) w = nttPow(w, NTT_MOD - 2);
        for (int i = 0; i < n; i += len)
            for (int j = 0, wn = 1; j < len / 2; j++, wn = int(wn * w % NTT_MOD)) {
                int u = a[i + j], v = int(1LL * a[i + j + len / 2] * wn % NTT_MOD);
                a[i + j] = u + v < NTT_MOD ? u + v : u + v - NTT_MOD;
                a[i + j + len / 2] = u - v >= 0 ? u - v : u - v + NTT_MOD;
            }
    }
    if (invert) {
        ll inv = nttPow(n, NTT_MOD - 2);
        for (int& x : a) x = int(x * inv % NTT_MOD);
    }
}
vector<int> multiply(vector<int> a, vector<int> b) {
    if (a.empty() || b.empty()) return {};
    int need = a.size() + b.size() - 1, n = 1;
    while (n < need) n <<= 1;
    a.resize(n), b.resize(n);
    ntt(a, false), ntt(b, false);
    for (int i = 0; i < n; i++) a[i] = int(1LL * a[i] * b[i] % NTT_MOD);
    ntt(a, true);
    a.resize(need);
    return a;
}

int main() {
    int n; cin >> n; vector<int> a(n), b(n), score(n);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;
    for (int bit = 1; bit <= 16; bit *= 2) {
        vector<int> x(2*n), y(n);
        for (int i = 0; i < n; i++) {
            x[i] = x[i+n] = !(a[i]&bit); y[n-1-i] = !(b[i]&bit);
        }
        auto c = multiply(x,y);
        for (int s = 0; s < n; s++) score[s] += bit*(n-c[n-1+s]);
    }
    cout << *max_element(all(score)) << '\n';
    return 0;
}
