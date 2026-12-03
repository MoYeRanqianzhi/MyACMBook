#include "../prelude.h"
#include "../../code/number-theory/mint.cpp"
#include "../../code/comb-linalg/burnside.cpp"

int main() {
    mt19937 rng(424);
    for (int n = 1; n <= 6; n++)
        for (int t = 0; t < 6; t++) {
            int k = 1 + rng() % 3, ways = 1;
            for (int i = 0; i < n; i++)
                ways *= k;
            set<vector<int>> group;
            for (int i = 0; i < n; i++)
                for (int sign : {1, -1}) {
                    if (t % 2 && sign == -1)
                        continue;
                    vector<int> v(n);
                    for (int j = 0; j < n; j++)
                        v[j] = (i + sign * j + n) % n;
                    group.insert(v);
                }
            set<vector<int>> reps;
            for (int i = 0; i < ways; i++) {
                vector<int> a(n);
                int x = i;
                for (int& v : a) {
                    v = x % k;
                    x /= k;
                }
                auto best = a;
                for (auto& p : group) {
                    vector<int> b(n);
                    for (int j = 0; j < n; j++)
                        b[j] = a[p[j]];
                    best = min(best, b);
                }
                reps.insert(best);
            }
            assert(orbits({all(group)}, k).v == sz(reps));
            if (k == 2) {
                vector<int> want(n + 1), coeff(n + 1);
                for (auto& a : reps)
                    ++want[count(all(a), 1)];
                for (auto& p : group) {
                    vector<bool> seen(n);
                    vector<int> product(n + 1);
                    product[0] = 1;
                    for (int i = 0; i < n; i++)
                        if (!seen[i]) {
                            int len = 0;
                            for (int j = i; !seen[j]; j = p[j]) {
                                seen[j] = true;
                                ++len;
                            }
                            for (int j = n; j >= len; j--)
                                product[j] += product[j - len];
                        }
                    for (int j = 0; j <= n; j++)
                        coeff[j] += product[j];
                }
                for (int j = 0; j <= n; j++)
                    assert(coeff[j] == want[j] * sz(group));
            }
        }
}
