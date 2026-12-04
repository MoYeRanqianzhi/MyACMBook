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

void solve() {
    int n;
    cin >> n;
    int b = n - 2;
    cout << "Yes\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int x;
            if (i < b) x = i + 1;               // 整行相同，不能选作边界。
            else if (j < b) x = b + j + 1;      // 最后两行在这一列相等。
            else x = 2 * b + 1 + 2 * (i - b) + (j - b);
            cout << x << (j + 1 == n ? '\n' : ' ');
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
