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

struct DSU {
    vector<int> f, siz;
    DSU(int n = 0) { init(n); }
    void init(int n) {
        f.resize(n + 1);
        iota(f.begin(), f.end(), 0);
        siz.assign(n + 1, 1);
    }
    int find(int x) {
        while (f[x] != x) x = f[x] = f[f[x]];
        return x;
    }
    bool same(int a, int b) { return find(a) == find(b); }
    bool merge(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return false;
        if (siz[a] < siz[b]) swap(a, b);
        f[b] = a;
        siz[a] += siz[b];
        return true;
    }
    int size(int x) { return siz[find(x)]; }
};

void solve() {
    int r, c;
    cin >> r >> c;
    DSU d(2 * r);
    auto opposite = [r](int u) { return u <= r ? u + r : u - r; };
    vector<int> count((c + 1) / 2), first(sz(count));
    bool ok = true;
    for (int i = 1; i <= r; ++i) {
        string row;
        cin >> row;
        for (int j = 0; j < c; ++j) if (row[j] == '1') {
            int mirror = c - 1 - j, key = min(j, mirror);
            int u = j <= mirror ? i : i + r;
            ++count[key];
            if (count[key] == 1) first[key] = u;
            else if (count[key] > 2 || j == mirror) ok = false;
            else {
                // 两个“落在左列”的命题必须一真一假。
                d.merge(u, opposite(first[key]));
                d.merge(opposite(u), first[key]);
            }
        }
    }
    int roots = 0;
    for (int i = 1; i <= 2 * r; ++i) {
        if (d.same(i, opposite(i))) ok = false;
        roots += d.find(i) == i;
    }
    ll ans = ok;
    for (int i = 0; i < roots / 2; ++i) ans = ans * 2 % MOD;
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
