#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    // 这里以求和为例，换成题目的暴力算法。
    cout << accumulate(a.begin(), a.end(), 0LL) << '\n';
    return 0;
}
