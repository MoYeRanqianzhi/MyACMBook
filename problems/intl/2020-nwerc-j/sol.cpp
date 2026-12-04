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
    int c, t;
    cin >> c >> t;
    vector<vector<int>> g(c + 1);
    for (int i = 0, a, b; i < t; ++i) {
        cin >> a >> b;
        g[a].push_back(b); g[b].push_back(a);
    }
    // 0 未访问，1 在路径上，2 已退栈；nextEdge 记下回来后从哪里继续。
    vector<int> state(c + 1), nextEdge(c + 1), path{1};
    state[1] = 1;
    int unseen = c - 1, done = 0;
    while (unseen != done) {
        int u = path.back();
        int& i = nextEdge[u];
        while (i < sz(g[u]) && state[g[u][i]] != 0) ++i;
        if (i < sz(g[u])) {
            int v = g[u][i++];
            state[v] = 1; path.push_back(v);
            --unseen;
        } else {
            state[u] = 2; path.pop_back();
            ++done;
        }
    }
    cout << sz(path) << ' ' << done << '\n';
    for (int i = 0; i < sz(path); ++i)
        cout << path[i] << (i + 1 == sz(path) ? '\n' : ' ');
    for (int group : {0, 2}) {
        int printed = 0;
        for (int v = 1; v <= c; ++v) if (state[v] == group) {
            if (printed++) cout << ' ';
            cout << v;
        }
        cout << '\n';  // 这组没有结点时也要输出一行
    }
    return 0;
}
