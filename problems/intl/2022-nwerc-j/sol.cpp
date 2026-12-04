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
    int n;
    cin >> n;
    vector<tuple<int, int, int>> order;
    for (int id = 0; id < n; ++id) {
        int a, t;
        cin >> a >> t;
        order.emplace_back(a, -(a + t), id);  // 同时到达时，较晚离开的人先处理
    }
    sort(all(order));
    vector<int> ans(n);
    map<int, int> best;  // 离开时间从小到大，对应的可信度严格下降
    for (auto [a, negR, id] : order) {
        int r = -negR;
        auto it = best.lower_bound(r);
        ans[id] = it == best.end() ? 0 : it->second + 1;
        it = best.insert_or_assign(r, ans[id]).first;
        // 更早离开且不比当前人可信的候选，对后面任何人都不再有用。
        while (it != best.begin() && prev(it)->second <= ans[id])
            best.erase(prev(it));
    }
    for (int i = 0; i < n; ++i) cout << ans[i] << (i + 1 == n ? '\n' : ' ');
    return 0;
}
