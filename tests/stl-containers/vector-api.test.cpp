#include "../prelude.h"
#include "../../code/stl-containers/vector-api.cpp"

int main() {
    mt19937 g(71);
    vector<int> v;
    try { (void)v.at(0); assert(false); } catch (const out_of_range&) {}
    v.reserve(32); assert(v.capacity() >= 32 && v.empty());
    v.emplace_back(INT_MIN); v.push_back(INT_MAX);
    assert(v.front() == INT_MIN && v.back() == INT_MAX && v.data()[1] == v.at(1));
    auto p = v.insert(v.begin() + 1, 0); assert(*p == 0);
    assert(*v.erase(p) == INT_MAX); v.pop_back();
    v.resize(3, 1); assert((v == vector<int>{INT_MIN, 1, 1}));
    v.assign(2, 9); vector<int> w; v.swap(w);
    assert(v.empty() && w == vector<int>(2, 9));
    auto cap = w.capacity(); w.clear(); assert(w.empty() && w.capacity() == cap);
    for (int n = 0; n < 23; ++n) {
        vector<int> src(n); for (int& x : src) x = int(g() % 7);
        for (int i = 0; i <= n; ++i) for (int k = 0; k <= n + 1; ++k) {
            v = src; vector<int> ref;
            for (int j = 0; j < n; ++j) if (j < i || j >= i + k) ref.push_back(src[j]);
            auto ans = cut(v, i, k);
            assert(v == ref && ans == (i < sz(ref) ? optional{ref[i]} : nullopt));
        }
    }
}
