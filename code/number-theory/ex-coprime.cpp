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
    int n; cin >> n; vector<int> a(n);
    for (int& x : a) cin >> x;
    int m = *max_element(all(a)), g = 0;
    vector<int> factor(m + 1); vector<bool> seen(m + 1);
    for (int p = 2; p <= m; p++) if (!factor[p])
        for (int j = p; j <= m; j += p) if (!factor[j]) factor[j] = p;
    bool pairs = true;
    for (int x : a) {
        g = gcd(g, x);
        while (x > 1) {
            int p = factor[x];
            if (seen[p]) pairs = false;
            seen[p] = true;
            do { x /= p; } while (x % p == 0);  // 同一个数里的 p 只记一次
        }
    }
    cout << (pairs ? "pairwise coprime" : g == 1 ? "setwise coprime" : "not coprime")
         << '\n';
    return 0;
}
