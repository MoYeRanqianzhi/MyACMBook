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
    int n, m;
    cin >> n >> m;
    vector<int> last(m + 1), prev(m + 1);
    for (int i = 1; i <= n; ++i) {
        int p, x;
        cin >> p;
        while (p--) {
            cin >> x;
            prev[x] = last[x];
            last[x] = i;
        }
    }
    vector<bool> fixed(n + 1);
    for (int x = 1; x <= m; ++x) {
        if (prev[x] && prev[x] + 1 == last[x]) fixed[prev[x]] = true;
    }
    for (int i = 1; i < n; ++i) if (!fixed[i]) {
        cout << "Yes\n";
        for (int j = 1; j <= n; ++j) {
            // 只改动这两个编号，其余操作的相对顺序全部保留。
            int id = j == i ? i + 1 : (j == i + 1 ? i : j);
            cout << id << (j == n ? '\n' : ' ');
        }
        return;
    }
    cout << "No\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
