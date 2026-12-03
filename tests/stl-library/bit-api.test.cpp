#include "../prelude.h"
#include "../../code/stl-library/bit-api.cpp"

int main() {
    mt19937_64 g(109);
    vector<ull> cases = {0, 1, 2, 3, 1ULL<<40, 1ULL<<63, ULLONG_MAX};
    for (int i = 0; i < 240; ++i) cases.push_back(g());
    for (ull v : cases) {
        vector<int> pos, low; unsigned u = unsigned(v);
        for (int i = 0; i < 64; ++i) if (v >> i & 1) {
            pos.push_back(i); if (i < 32) low.push_back(i);
        }
        assert(setBits(v) == pos && popcount(v) == sz(pos));
        assert(__builtin_popcount(u) == sz(low) && __builtin_popcountll(v) == sz(pos));
        if (u) {
            assert(__builtin_ctz(u) == low.front() &&
                   __builtin_clz(u) == 31-low.back());
            assert(__lg(u) == unsigned(low.back()));
        }
        if (v) {
            assert(__builtin_ctzll(v) == pos.front());
            assert(__builtin_clzll(v) == 63-pos.back() && __lg(v) == ull(pos.back()));
        }
        assert(countr_zero(v) == (v ? pos.front() : 64));
        assert(countl_zero(v) == (v ? 63-pos.back() : 64));
        assert(bit_width(v) == (v ? pos.back()+1 : 0) &&
               has_single_bit(v) == (sz(pos) == 1));
        assert(bit_floor(v) == (v ? 1ULL<<pos.back() : 0));
        if (v <= (1ULL<<63)) {
            ull p = 1; while (p < v) p *= 2; assert(bit_ceil(v) == p);
        }
        ull left = (v<<1) | (v>>63), right = (v>>1) | (v<<63);
        assert(rotl(v, 1) == left && rotr(v, 1) == right && rotl(v, 64) == v);
    }
}
