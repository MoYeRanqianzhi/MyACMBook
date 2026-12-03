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
int main() {
    int n; cin >> n; vector<int> a(n), b(n), score(n);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;
    int len = bit_ceil((unsigned)(3*n-1));  // 两段 A 与反转的 B 相乘要留足空间
    for (int bit = 1; bit <= 16; bit *= 2) {
        vector<int> x(len), y(len);
        for (int i = 0; i < n; i++) {
            x[i] = x[i+n] = !(a[i]&bit); y[n-1-i] = !(b[i]&bit);
        }
        ntt(x,false); ntt(y,false);
        for (int i = 0; i < len; i++) x[i] = (ll)x[i]*y[i] % NTT_MOD;
        ntt(x,true);
        for (int s = 0; s < n; s++) score[s] += bit*(n-x[n-1+s]);
    }
    cout << *max_element(all(score)) << '\n';
    return 0;
}
