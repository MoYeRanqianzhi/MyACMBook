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
    int n;
    cin >> n;
    vector<int> t(n), ans(n);
    for (int& x : t) cin >> x;
    sort(all(t));
    int l = 0, r = n - 1;
    for (int k = 0; k < n; ++k) {
        // 从答案末尾往前填；每一次跨过的区间都包含下一次跨过的区间。
        ans[n - 1 - k] = k % 2 == 0 ? t[r--] : t[l++];
    }
    for (int i = 0; i < n; ++i) cout << ans[i] << (i + 1 == n ? '\n' : ' ');
    return 0;
}
