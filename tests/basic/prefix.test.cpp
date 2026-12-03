#include "../prelude.h"
#include "../../code/basic/prefix.cpp"

int main() {
    mt19937 rng(315);
    for (int t = 0; t < 180; ++t) {
        int n = rng()%8, m = n ? rng()%7 : 0;
        vector<ll> a(n), diff(n+1); Grid g(n, vector<ll>(m)), d(n+1, vector<ll>(m+1));
        for (int z = 0; z < 20; ++z) {
            int x = rng()%(n+1), u = rng()%(n+1), y = rng()%(m+1), v = rng()%(m+1);
            if (x > u) swap(x,u);
            if (y > v) swap(y,v);
            ll k = (int)(rng()%17)-8;
            diff[x] += k; diff[u] -= k; addRect(d,x,y,u,v,k);
            for (int i = x; i < u; ++i) {
                a[i] += k; for (int j = y; j < v; ++j) g[i][j] += k;
            }
        }
        auto s = prefix(a), restored = prefix(diff); auto h = prefix2(g), back = prefix2(d);
        for (int i = 0; i < n; ++i) {
            assert(a[i] == restored[i+1]);
            for (int j = 0; j < m; ++j) assert(g[i][j] == back[i+1][j+1]);
        }
        for (int l = 0; l <= n; ++l) for (int r = l; r <= n; ++r) {
            assert(s[r]-s[l] == accumulate(a.begin()+l,a.begin()+r,0LL));
            for (int y = 0; y <= m; ++y) for (int v = y; v <= m; ++v) {
                ll sum = 0;
                for (int i=l;i<r;++i) sum += accumulate(g[i].begin()+y,g[i].begin()+v,0LL);
                assert(rect(h,l,y,r,v) == sum);
            }
        }
    }
}
