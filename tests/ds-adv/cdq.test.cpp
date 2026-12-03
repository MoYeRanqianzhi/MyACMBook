#include "../prelude.h"
#include "../../code/ds/bit.cpp"
#include "../../code/ds-adv/cdq.cpp"

int main() {
    mt19937 rng(94723);
    for (int j = 0; j < 200; ++j) {
        vector<Event> e;
        vector<ll> ans;
        for (int i = rng() % 90; i--;) {
            int x = int(rng() % 12) - 6, y = 1 + rng() % 8;
            if (rng() % 2)
                e.push_back({x, y, -1, int(rng() % 31) - 15});
            else {
                ll s = 0;
                for (auto p : e)
                    if (p.id < 0 && p.x <= x && p.y <= y)
                        s += p.w;
                e.push_back({x, y, sz(ans), 0});
                ans.push_back(s);
            }
        }
        assert(dominance(e, 8, sz(ans)) == ans);
    }
}
