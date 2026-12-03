#include "../prelude.h"
#include "../../code/stl-containers/chash.cpp"
#include "../../code/stl-library/pbds.cpp"
#include "../../code/stl-library/pbds-api.cpp"

int main() {
    mt19937 g(116);
    __gnu_pbds::gp_hash_table<ll, int, SafeHash> salted;
    salted[LLONG_MIN] = 2; assert(salted.find(LLONG_MIN)->second == 2);
    for (int n = 0; n < 55; ++n) {
        Counts cnt; map<int,int> freq; MeldHeap a, b; vector<int> ref;
        ordered_set<pii> s;
        for (int i = 0; i < n; ++i) {
            int x = int(g() % 11) - 5; ++cnt[x]; ++freq[x]; (i % 2 ? a : b).push(x);
            s.insert({x, i}); ref.push_back(x);
        }
        for (int k = -6; k <= 6; ++k) {
            auto it = cnt.find(k); assert((it != cnt.end()) == freq.contains(k));
            if (it != cnt.end()) assert(it->second == freq.at(k));
            assert(cnt.erase(k) == bool(freq.erase(k)));
            auto smaller = [k](int x) { return x < k; };
            assert(s.order_of_key({k, -1}) == count_if(all(ref), smaller));
        }
        sort(all(ref)); auto mx = meldMax(a,b);
        assert(b.empty() && mx == (n ? optional{ref.back()} : nullopt));
        for (int i = n-1; i >= 0; --i) { assert(a.top() == ref[i]); a.pop(); }
        assert(a.empty() && cnt.empty());
    }
}
