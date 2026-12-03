#include "../prelude.h"
#include "../../code/template/dir.cpp"

int main() {
    assert(vector<int>(dx, dx + 4) == vector<int>({-1, 0, 1, 0}));
    assert(vector<int>(dy, dy + 4) == vector<int>({0, 1, 0, -1}));
    mt19937 gen(20251030);
    for (int r = 0; r < 200; r++) {
        int h = 1 + gen() % 10, w = 1 + gen() % 10;
        int x = gen() % h, y = gen() % w;
        for (int k : {4, 8}) {
            set<pii> got, want;
            for (int i = 0; i < k; i++) {
                int u = x + dx[i], v = y + dy[i];
                if (0 <= u && u < h && 0 <= v && v < w)
                    assert(got.emplace(u, v).second);
            }
            for (int u = 0; u < h; u++)
                for (int v = 0; v < w; v++) {
                    int a = abs(x - u), b = abs(y - v);
                    if (k == 4 ? a + b == 1 : max(a, b) == 1) want.emplace(u, v);
                }
            assert(got == want);
        }
    }
}
