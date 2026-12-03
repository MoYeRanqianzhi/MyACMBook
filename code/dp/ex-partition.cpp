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
    int n; cin >> n; vector<int> a(n);
    for (int& x : a) cin >> x;
    int sum = accumulate(all(a), 0), half = sum / 2;
    vector<char> can(half + 1); can[0] = true;
    for (int x : a) for (int j = half; j >= x; --j) can[j] |= can[j - x];
    if (sum % 2 || !can[half]) { cout << "0\n"; return 0; }
    int i = 0;
    for (int j = 1; j < n; ++j)
        if ((a[j] & -a[j]) < (a[i] & -a[i])) i = j;
    cout << "1\n" << i + 1 << '\n';
    return 0;
}
