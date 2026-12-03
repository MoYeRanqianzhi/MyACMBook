#include "../prelude.h"
#include "../../code/ds/bit-2d.cpp"

int main() {
    mt19937_64 rng(20251203);
    BIT2D empty(0, 0);
    assert(empty.sum(0, 0) == 0);
    for (int r = 0; r < 200; r++) {
        int n = r % 12 + 1, m = r % 9 + 1;
        BIT2D t(n, m);
        vector<vector<ll>> a(n + 1, vector<ll>(m + 1));
        for (int i = 0; i < 80; i++) {
            int x = i % 4 == 0 ? n : 1 + rng() % n;
            int y = i % 5 == 0 ? m : 1 + rng() % m;
            ll v = (int(rng() % 31) - 15) * 1000000000000LL;
            t.add(x, y, v);
            a[x][y] += v;
            int x1 = 1 + rng() % n, x2 = x1 + rng() % (n - x1 + 1);
            int y1 = 1 + rng() % m, y2 = y1 + rng() % (m - y1 + 1);
            ll want = 0;
            for (int u = x1; u <= x2; u++)
                for (int w = y1; w <= y2; w++) want += a[u][w];
            assert(t.query(x1, y1, x2, y2) == want);
            assert(t.query(x, y, x, y) == a[x][y]);
            assert(t.sum(0, m) == 0 && t.sum(n, 0) == 0);
        }
    }
}
