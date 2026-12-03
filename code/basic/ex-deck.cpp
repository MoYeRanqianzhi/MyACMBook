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
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    int l = 0, r = n - 1;
    while (l + 1 < n && a[l] <= a[l + 1]) ++l;
    if (l == n - 1) { cout << "1 1\n"; return 0; }
    while (a[r - 1] <= a[r]) --r;
    // 两端相等的牌也要一起翻，否则端点外面仍有逆序。
    while (l && a[l - 1] == a[l]) --l;
    while (r + 1 < n && a[r + 1] == a[r]) ++r;
    reverse(a.begin() + l, a.begin() + r + 1);
    if (is_sorted(all(a))) cout << l + 1 << ' ' << r + 1 << '\n';
    else cout << "impossible\n";
    return 0;
}
