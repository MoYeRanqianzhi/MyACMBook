#include "../prelude.h"
#include "../../code/comb-linalg/grundy.cpp"

int main() {
    mt19937 rng(81);
    for (int t = 0; t < 200; t++) {
        int n = 1 + rng() % 15;
        vector<vector<int>> g(n);
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                if (rng() % 3 == 0)
                    g[i].push_back(j);
        auto s = grundy(g);
        vector win(n, vector<bool>(n));
        for (int i = n - 1; i >= 0; i--)
            for (int j = n - 1; j >= 0; j--) {
                bool w = false;
                for (int x : g[i])
                    w |= !win[x][j];
                for (int y : g[j])
                    w |= !win[i][y];
                win[i][j] = w;
                assert(w == bool(s[i] ^ s[j]));
            }
    }
    for (int k = 1; k <= 8; k++) {
        vector<vector<int>> g(41);
        for (int i = 0; i < 40; i++)
            for (int d = 1; d <= k && i + d <= 40; d++)
                g[i].push_back(i + d);
        auto s = grundy(g);
        for (int i = 0; i <= 40; i++)
            assert(s[i] == (40 - i) % (k + 1));
    }
    for (bool misere : {false, true}) {
        bool w[6][6][6]{};
        for (int a = 0; a < 6; a++)
            for (int b = 0; b < 6; b++)
                for (int c = 0; c < 6; c++) {
                    bool v = misere && !(a + b + c);
                    for (int i = 0; i < a; i++)
                        v |= !w[i][b][c];
                    for (int i = 0; i < b; i++)
                        v |= !w[a][i][c];
                    for (int i = 0; i < c; i++)
                        v |= !w[a][b][i];
                    w[a][b][c] = v;
                    assert(v == (misere && max({a, b, c}) <= 1 ? (a + b + c) % 2 == 0
                                                               : (a ^ b ^ c) != 0));
                }
    }
}
