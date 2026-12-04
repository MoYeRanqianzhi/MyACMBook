#include "../prelude.h"
#include "../../code/ds-adv/sequence-treap.cpp"

int main() {
    mt19937 rng(13701);
    for (int rep = 0; rep < 150; ++rep) {
        SeqTreap t; t.gen.seed(rng()); vector<int> a;
        for (int q = 0; q < 100; ++q) {
            if (rng() % 4 == 0) { int x = rng() % 5; t.append(x); a.push_back(x); }
            int l = rng() % (sz(a)+1), r = rng() % (sz(a)+1);
            if (l > r) swap(l, r);
            reverse(a.begin()+l, a.begin()+r); t.reverse(l,r);
            // 在副本上下推，原树保留尚未传给儿子的翻转标记。
            auto copy = t; vector<int> got;
            auto walk = [&](auto&& self, int p) -> int {
                if (!p) return 0;
                copy.push(p); int s = self(self, copy.t[p].l);
                got.push_back(copy.t[p].val); s += 1 + self(self, copy.t[p].r);
                assert(s == copy.t[p].size); return s;
            };
            walk(walk, copy.root); assert(got == a);
        }
    }
    {
        // 二十万项时树高仍要是对数级，优先级退化成同一个值就会递归过深。
        SeqTreap t; vector<int> a(200000); iota(all(a), 0);
        for (int x : a) t.append(x);
        for (int q = 0; q < 50; ++q) {
            int l = rng() % sz(a), r = l + 1 + rng() % (sz(a) - l);
            reverse(a.begin()+l, a.begin()+r); t.reverse(l, r);
        }
        vector<int> got; int depth = 0;
        auto walk = [&](auto&& self, int p, int d) -> void {
            if (!p) return;
            depth = max(depth, d); t.push(p); self(self, t.t[p].l, d+1);
            got.push_back(t.t[p].val); self(self, t.t[p].r, d+1);
        };
        walk(walk, t.root, 1); assert(got == a && depth < 200);
    }
}
