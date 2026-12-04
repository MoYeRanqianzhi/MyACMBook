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
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll s;
    cin >> s;
    ll k = 1;
    while (4 * k * k <= s) ++k;
    auto check = [&](ll d) {
        ll count = 0, y = 2 * k;
        // 只数第一象限。横坐标增大时，允许的最大纵坐标不会变大。
        for (ll x = 1; y > 0; ++x) {
            while (y > 0 && x * x + y * y > d) --y;
            count += y;
        }
        return 4 * count > s;
    };
    ll lo = 0, hi = 2 * k * k;  // 圆内至少容得下边长为 2k 的正方形
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        if (check(mid)) hi = mid;
        else lo = mid + 1;
    }
    cout << fixed << setprecision(12) << sqrtl(lo) << '\n';
    return 0;
}
