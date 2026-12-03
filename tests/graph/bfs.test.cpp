#include "../prelude.h"
#include "../../code/graph/bfs.cpp"

int main() {
    mt19937 rng(94723);
    for (int n = 0; n < 16; ++n)
        for (int z = 0; z < 20; ++z) {
            vector<vector<int>> g(n);
            vector<int> s;
            vector<vector<int>> d(n, vector<int>(n, 1000));
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < n; ++j)
                    if (rng() % 5 == 0)
                        g[i].push_back(j), d[i][j] = 1;
                d[i][i] = 0;
                if (rng() % 3 == 0)
                    s.push_back(i), s.push_back(i);
            }
            for (int k = 0; k < n; ++k)
                for (int i = 0; i < n; ++i)
                    for (int j = 0; j < n; ++j)
                        d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
            auto a = bfs(g, s);
            for (int i = 0; i < n; ++i) {
                int x = 1000;
                for (int j : s)
                    x = min(x, d[j][i]);
                assert(a[i] == (x == 1000 ? -1 : x));
            }
        }
}
