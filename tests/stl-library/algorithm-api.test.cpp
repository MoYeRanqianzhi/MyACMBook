#include "../prelude.h"
#include "../../code/stl-library/algorithm-api.cpp"

int main() {
    mt19937 g(105);
    for (int n = 0; n < 35; ++n) {
        vector<int> a(n); for (int& x : a) x = int(g() % 7) - 3;
        multiset<int> bag(all(a)); vector<int> ref(all(bag));
        for (int k = 0; k <= n; ++k) {
            vector<int> first(ref.begin(), ref.begin() + k);
            assert(smallest(a, k) == first);
            auto v = a; partial_sort(v.begin(), v.begin() + k, v.end());
            assert(equal(all(first), v.begin()));
            if (k < n) {
                v = a; auto m = v.begin() + k; nth_element(v.begin(), m, v.end());
                assert(*m == ref[k]);
                for (auto i = v.begin(); i != m; ++i)
                    for (auto j = m; j != v.end(); ++j) assert(*i <= *j);
            }
        }
        vector<pii> pairs; for (int i = 0; i < n; ++i) pairs.emplace_back(a[i], i);
        stable_sort(all(pairs), [](pii x, pii y) { return x.first < y.first; });
        for (int i = 1; i < n; ++i) assert(pairs[i - 1] < pairs[i]);
        auto neg = [](int x) { return x < 0; }; auto v = a;
        auto cut = partition(all(v), neg); assert(is_partitioned(all(v), neg));
        assert(cut - v.begin() == distance(bag.begin(), bag.lower_bound(0)));
        assert(multiset<int>(all(v)) == bag && is_sorted(all(ref)));
        for (int x = -4; x <= 4; ++x) {
            int i = 0; while (i < n && a[i] != x) ++i;
            assert(find(all(a), x) - a.begin() == i &&
                   count(all(a), x) == bag.count(x));
            auto [p, q] = equal_range(all(ref), x);
            assert(p == lower_bound(all(ref), x) && q == upper_bound(all(ref), x));
            assert(p - ref.begin() == distance(bag.begin(), bag.lower_bound(x)));
            assert(q - p == bag.count(x) &&
                   binary_search(all(ref), x) == bag.contains(x));
        }
        auto heap = a; make_heap(all(heap)); heap.push_back(5); push_heap(all(heap));
        assert(heap.front() == 5); pop_heap(all(heap)); assert(heap.back() == 5);
        heap.pop_back(); sort_heap(all(heap)); assert(heap == ref);
        vector<int> needle = {-1, 2};
        int hit = 0; while (hit+1 < n && (a[hit] != -1 || a[hit+1] != 2)) ++hit;
        assert(search(all(a), all(needle)) - a.begin() == (hit+1 < n ? hit : n));
        assert(search(all(a), needle.begin(), needle.begin()) == a.begin());
        int adj = 1; while (adj < n && a[adj-1] != a[adj]) ++adj;
        assert(adjacent_find(all(a)) - a.begin() == (adj < n ? adj-1 : n));
        assert(equal(all(a), all(ref)) == (a == ref));
        assert(lexicographical_compare(all(a), all(needle)) == (a < needle));
        vector<int> picked, expected; copy_if(all(a), back_inserter(picked), neg);
        for (int x : a) if (x < 0) expected.push_back(x);
        assert(picked == expected); replace(all(picked), -1, 7);
        for (int& x : expected) if (x == -1) x = 7;
        assert(picked == expected);
        sort(all(v), greater<int>()); assert(equal(all(v), ref.rbegin()));
        assert(lower_bound(all(v), 0, greater<int>()) - v.begin() ==
               distance(bag.upper_bound(0), bag.end()));
        int negs = 0, first = 0; for (int x : a) negs += x < 0;
        while (first < n && a[first] >= 0) ++first;
        assert(find_if(all(a), neg) - a.begin() == first &&
               count_if(all(a), neg) == negs);
        assert(all_of(all(a), neg) == (negs == n) && any_of(all(a), neg) == bool(negs));
        assert(none_of(all(a), neg) == !negs);
        auto [lo, hi] = minmax_element(all(a));
        assert(lo == min_element(all(a)));
        if (n) {
            auto lastMax = find(a.rbegin(), a.rend(), ref.back());
            assert(lo == find(all(a), ref.front()) && hi == prev(lastMax.base()));
            assert(max_element(all(a)) == find(all(a), ref.back()));
        } else assert(lo == a.end() && hi == a.end() && max_element(all(a)) == a.end());
        v = a; vector<int> compact, nonzero, pos;
        for (int x : a) {
            if (compact.empty() || compact.back() != x) compact.push_back(x);
            if (x) nonzero.push_back(x);
            if (x >= 0) pos.push_back(x);
        }
        auto e = unique(all(v));
        assert(sz(v) == n && equal(v.begin(), e, all(compact)));
        v = a; e = remove(all(v), 0); assert(equal(v.begin(), e, all(nonzero)));
        v = a; e = remove_if(all(v), neg); assert(equal(v.begin(), e, all(pos)));
        v = a; reverse(all(v)); assert(equal(all(v), a.rbegin()));
        v = a; int k = n / 2; auto split = rotate(v.begin(), v.begin() + k, v.end());
        for (int i = 0; i < n; ++i) assert(v[i] == a[(i + k) % n]);
        assert(split == v.begin() + (n - k));
        vector<int> b(n), c; fill(all(b), -8); fill_n(b.begin(), k, 7);
        for (int i = 0; i < n; ++i) assert(b[i] == (i < k ? 7 : -8));
        copy(all(a), back_inserter(c)); assert(c == a); c.resize(n + 1);
        copy_backward(c.begin(), c.begin() + n, c.end());
        assert(equal(all(a), c.begin()+1));
        transform(all(a), b.begin(), [](int x) { return x * x; });
        for (int i = 0; i < n; ++i) assert(b[i] == a[i] * a[i]);
        b = {-2, -2, 3, 4}; vector<int> out[4];
        merge(all(ref), all(b), back_inserter(out[0]));
        set_union(all(ref), all(b), back_inserter(out[1]));
        set_intersection(all(ref), all(b), back_inserter(out[2]));
        set_difference(all(ref), all(b), back_inserter(out[3]));
        for (int x = -4; x <= 4; ++x) {
            int u = bag.count(x), w = count(all(b), x);
            int expected[] = {u+w, max(u,w), min(u,w), max(u-w,0)};
            for (int i = 0; i < 4; ++i) {
                assert(is_sorted(all(out[i])) && count(all(out[i]), x) == expected[i]);
            }
        }
    }
    vector<int> v = {1, 1, 2}, last = {2, 1, 1};
    assert(!prev_permutation(all(v)) && v == last);
    assert(!next_permutation(all(v)) && (v == vector<int>{1, 1, 2}));
    assert(next_permutation(all(v)) && (v == vector<int>{1, 2, 1}));
    assert(prev_permutation(all(v)) && (v == vector<int>{1, 1, 2}));
    int x = -4, y = 5; swap(x, y); assert(x == 5 && y == -4 && clamp(x, -1, 2) == 2);
}
