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

struct Pt {
    ll x = 0, y = 0;
    Pt operator+(const Pt& o) const { return {x + o.x, y + o.y}; }
    Pt operator-(const Pt& o) const { return {x - o.x, y - o.y}; }
    Pt operator*(ll k) const { return {x * k, y * k}; }
    bool operator<(const Pt& o) const { return tie(x, y) < tie(o.x, o.y); }
    bool operator==(const Pt& o) const { return x == o.x && y == o.y; }
};
ll dot(Pt a, Pt b) { return a.x * b.x + a.y * b.y; }
ll cross(Pt a, Pt b) { return a.x * b.y - a.y * b.x; }

ll tsp(const vector<vector<ll>>& w) {
    int n = sz(w), end = 1 << n;
    if (n == 1) return 0;
    vector<vector<ll>> d(end, vector<ll>(n, LINF));
    d[1][0] = 0;  // 只访问过起点 0
    for (int s = 1; s < end; s += 2) for (int u = 0; u < n; ++u) {
        if (d[s][u] == LINF) continue;
        for (int v = 1; v < n; ++v) if (!(s >> v & 1) && w[u][v] != LINF) {
            ll& next = d[s | (1 << v)][v];
            next = min(next, d[s][u] + w[u][v]);
        }
    }
    ll ans = LINF;
    for (int u = 1; u < n; ++u) if (d.back()[u] != LINF && w[u][0] != LINF)
        ans = min(ans, d.back()[u] + w[u][0]);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<Pt> p(n);
    for (auto& a : p) cin >> a.x >> a.y;
    long double ans = LINF;
    for (int a = 0; a < n; ++a) for (int b = 0; b < a; ++b) {
        Pt u = p[a] - p[b];
        // 0 是虚拟点；它到任何店的往返都不花路程。
        vector<vector<ll>> w(n + 1, vector<ll>(n + 1));
        for (int i = 0; i < n; ++i) for (int j = 0; j < i; ++j) {
            Pt v = p[i] - p[j];
            // 暂不除以方向向量的长度，使同一方向下的 DP 全用整数。
            w[i + 1][j + 1] = w[j + 1][i + 1] = abs(dot(u, v)) + abs(cross(u, v));
        }
        ans = min(ans, tsp(w) / sqrtl(dot(u, u)));
    }
    cout << fixed << setprecision(12) << ans << '\n';
    return 0;
}
