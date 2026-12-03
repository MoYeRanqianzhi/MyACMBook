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
    int n; cin >> n;
    vector<pii> p(n);
    for (auto& [x,y] : p) cin >> x >> y;
    ll rise = 0, run = 1;
    for (int i = 1; i+1 < n; i++) {
        auto [x,y] = p[i];
        ll dx = min(x-p.front().first, p.back().first-x);
        // 只比较斜率。到最后输出角度时，才需要反三角函数。
        if (y*run > rise*dx) rise = y, run = dx;
    }
    cout << fixed << setprecision(10) << atan2l(rise,run)*180/acosl(-1) << '\n';
    return 0;
}
