#include "../prelude.h"
#include "../../code/stl-library/random-api.cpp"

int main() {
    using namespace chrono;
    mt19937 g(112), same(112); mt19937_64 h(112), same64(112);
    for (int i = 0; i < 200; ++i) { assert(g() == same()); assert(h() == same64()); }
    auto t0 = steady_clock::now();
    for (int n = 0; n <= 35; ++n) for (int k = 0; k <= n; ++k) {
        auto v = sampleIds(n, k, g); set<int> ids(all(v));
        assert(sz(v) == k && sz(ids) == k);
        for (int x : ids) assert(0 <= x && x < n);
        int x = uniform_int_distribution<int>(-k,k)(g); assert(-k <= x && x <= k);
        double y = uniform_real_distribution(-2., 3.)(g); assert(-2 <= y && y < 3);
    }
    auto dt = steady_clock::now() - t0; assert(dt >= steady_clock::duration::zero());
    using Ms = milliseconds;
    auto ms = duration_cast<Ms>(dt); assert(ms.count() >= 0);
    assert(duration_cast<milliseconds>(microseconds(1999)).count() == 1);
}
