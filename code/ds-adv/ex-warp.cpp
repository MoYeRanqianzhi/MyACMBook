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
    int h,w,sx,sy,tx,ty; cin >> h >> w >> sx >> sy >> tx >> ty;
    vector<string> a(h); for (auto& row : a) cin >> row;
    int s=(sx-1)*w+sy-1, t=(tx-1)*w+ty-1;
    vector<int> d(h*w,INF); d[s]=0;
    deque<pii> q{{0,s}};
    while (!q.empty()) {
        auto [du,u]=q.front(); q.pop_front();
        if (du!=d[u]) continue;
        if (u==t) break;
        for (int i=-2; i<=2; ++i) for (int j=-2; j<=2; ++j) {
            int x=u/w+i, y=u%w+j;
            if (x<0 || x>=h || y<0 || y>=w || a[x][y]=='#') continue;
            int v=x*w+y, cost=abs(i)+abs(j)!=1;
            if (du+cost>=d[v]) continue;
            d[v]=du+cost;
            if (cost) q.emplace_back(d[v],v); else q.emplace_front(d[v],v);
        }
    }
    cout << (d[t]==INF ? -1 : d[t]) << '\n';
    return 0;
}
