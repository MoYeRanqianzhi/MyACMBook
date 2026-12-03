#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<ll> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    ll sum = 0, mx = LLONG_MIN;  // mx 从最小可能值开始，负数也能正确求最大值
    for (ll x : a) {
        sum += x;
        mx = max(mx, x);
    }
    cout << sum << ' ' << mx << '\n';
    return 0;
}
