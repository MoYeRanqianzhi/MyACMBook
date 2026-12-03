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
    int n, w; cin >> n >> w;
    vector<int> a(n), b(w);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;
    if (w == 1) { cout << n << '\n'; return 0; }
    // 从后往前做差分，差分后的 b[1] 到 b[w - 1] 才是模式。
    // 删掉 b[0]，让模式从下标 0 开始。
    for (int i = w - 1; i > 0; i--) b[i] -= b[i - 1];
    b.erase(b.begin());
    vector<int> pi(w - 1);
    for (int i = 1; i < sz(b); i++) {
        int j = pi[i - 1];
        while (j && b[i] != b[j]) j = pi[j - 1];
        pi[i] = j + (b[i] == b[j]);
    }
    int ans = 0, j = 0;
    for (int i = 1; i < n; i++) {
        int d = a[i] - a[i - 1];
        while (j && d != b[j]) j = pi[j - 1];
        j += d == b[j];
        if (j == sz(b)) ans++, j = pi[j - 1];  // 退到最长边界，才能找到重叠的下一次匹配
    }
    cout << ans << '\n';
    return 0;
}
