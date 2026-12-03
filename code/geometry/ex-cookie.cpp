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
    ll s; cin >> s;
    auto enough = [&](ll d) {
        ll cnt = 0, y = sqrtl(d);
        while ((y+1)*(y+1) <= d) ++y;
        for (ll x = 1; x*x <= d; x++) {
            while (x*x + y*y > d) --y;
            cnt += 4*y;  // 第一象限里，这一列有 y 个完整方格。
        }
        return cnt > s;
    };
    ll lo = 0, hi = 1;
    while (!enough(hi)) hi *= 2;
    while (hi-lo > 1) {
        ll m = (lo+hi)/2;
        if (enough(m)) hi = m;
        else lo = m;
    }
    cout << fixed << setprecision(10) << sqrtl(hi) << '\n';
    return 0;
}
