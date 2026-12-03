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
    int t; cin >> t;
    while (t--) {
        int n; cin >> n; vector<pii> seg(n); int end = 0;
        for (auto& [a,b] : seg) { cin >> a >> b; end = max(end, b); }
        vector sg(end + 1, vector<int>(end + 1));
        for (int len = 1; len < end; len++) for (int l = 1; l + len <= end; l++) {
            int r = l + len; vector<bool> seen(n + 1);
            for (auto [a,b] : seg) if (l <= a && b <= r) {
                int v = sg[l][a] ^ sg[b][r];  // 一步把空地分成左右两盘
                if (v <= n) seen[v] = true;
            }
            while (seen[sg[l][r]]) ++sg[l][r];
        }
        cout << (sg[1][end] ? "Alice" : "Bob") << '\n';
    }
    return 0;
}
