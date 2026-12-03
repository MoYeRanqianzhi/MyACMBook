#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    // 示例：求和。换题时改成该题的暴力解法。
    cout << accumulate(a.begin(), a.end(), 0LL) << '\n';
    return 0;
}
