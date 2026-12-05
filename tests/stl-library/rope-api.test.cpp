#include "../prelude.h"
#include "../../code/stl-library/rope-usage.cpp"

using R = crope;
static_assert(is_same_v<decltype(declval<R&>()[0]), char>);
static_assert(is_same_v<decltype(declval<R&>().at(0)), char>);

void check(const R& r, const string& s) {
    assert(r.size() == s.size() && r.empty() == s.empty());
    assert(string(r.begin(), r.end()) == s);
    if (!s.empty()) {
        assert(r.front() == s.front() && r.back() == s.back());
        for (size_t i = 0; i < s.size(); ++i) assert(r.at(i) == s[i] && r[i] == s[i]);
    }
}

int main() {
    mt19937 rng(140415);
    R r;
    string s;
    for (int step = 0; step < 780; ++step) {
        string src(1 + rng() % 50, 'a');
        for (char& c : src) c += rng() % 6;
        const char* a = src.data();
        size_t m = src.size(), f = rng() % m, e = f + rng() % (m - f + 1);
        char x = a[f];
        R t(a), old = r;
        string was = s, sub = src.substr(f, e - f);
        auto i = t.begin() + f, j = t.begin() + e;
        auto u = t.mutable_begin() + f, v = t.mutable_begin() + e;
        size_t p = rng() % (s.size() + 1), k = rng() % (s.size() - p + 1);
        check(R(), ""); check(R(x), string(1, x)); check(R(t), src);
        check(R(a, m), src); check(R(a + f, a + e), sub);
        size_t repeat = 1 + rng() % 200;
        check(R(repeat, x), string(repeat, x));
        check(R(i, j), sub); check(R(u, v), sub);
        check(t.substr(i, j), sub); check(t.substr(u, v), sub);
        check(t.substr(f), src.substr(f, 1));
        check(t.substr(i), src.substr(f, 1)); check(as_const(t).substr(u), src.substr(f, 1));
        check(r.substr(p, k), was.substr(p, k));
        assert(t.mutable_end() - t.mutable_begin() == ptrdiff_t(m));
        switch (step % 39) {
        case 0: r.insert(p, x); s.insert(p, 1, x); break;
        case 1: r.insert(p, t); s.insert(p, src); break;
        case 2: r.insert(p, repeat, x); s.insert(p, repeat, x); break;
        case 3: r.insert(p, a); s.insert(p, src); break;
        case 4: r.insert(p, a, e); s.insert(p, src.substr(0, e)); break;
        case 5: r.insert(p, a + f, a + e); s.insert(p, sub); break;
        case 6: r.insert(p, i, j); s.insert(p, sub); break;
        case 7: r.insert(p, u, v); s.insert(p, sub); break;
        case 8: r.erase(p, k); s.erase(p, k); break;
        case 9: if (p < s.size()) { r.replace(p, x); s[p] = x; } break;
        case 10: if (p < s.size()) { r.mutable_reference_at(p) = x; s[p] = x; } break;
        case 11: if (p < s.size()) { r.replace(p, t); s.replace(p, 1, src); } break;
        case 12: r.replace(p, k, t); s.replace(p, k, src); break;
        case 13: r.replace(p, k, x); s.replace(p, k, 1, x); break;
        case 14: if (p < s.size()) { r.replace(p, a); s.replace(p, 1, src); } break;
        case 15: r.replace(p, k, a); s.replace(p, k, src); break;
        case 16: if (p < s.size()) { r.replace(p, a, e); s.replace(p, 1, a, e); } break;
        case 17: r.replace(p, k, a, e); s.replace(p, k, a, e); break;
        case 18: if (p < s.size()) { r.replace(p, a + f, a + e); s.replace(p, 1, sub); } break;
        case 19: r.replace(p, k, a + f, a + e); s.replace(p, k, sub); break;
        case 20: if (p < s.size()) { r.replace(p, i, j); s.replace(p, 1, sub); } break;
        case 21: r.replace(p, k, i, j); s.replace(p, k, sub); break;
        case 22: if (p < s.size()) { r.replace(p, u, v); s.replace(p, 1, sub); } break;
        case 23: r.replace(p, k, u, v); s.replace(p, k, sub); break;
        case 24: assert(&r.append(x) == &r); s += x; break;
        case 25: assert(&r.append(t) == &r); s += src; break;
        case 26: assert(&r.append(repeat, x) == &r); s.append(repeat, x); break;
        case 27: assert(&r.append(a) == &r); s += src; break;
        case 28: assert(&r.append(a, e) == &r); s.append(a, e); break;
        case 29: assert(&r.append(a + f, a + e) == &r); s += sub; break;
        case 30: assert(&r.append(i, j) == &r); s += sub; break;
        case 31: r.push_back(x); s += x; break;
        case 32: r = r + t; s += src; break;
        case 33: r = r + x; s += x; break;
        case 34: r = r + a; s += src; break;
        case 35: assert(&(r += t) == &r); s += src; break;
        case 36: assert(&(r += x) == &r); s += x; break;
        case 37: assert(&(r += a) == &r); s += src; break;
        case 38: assert(&(r = t) == &r); s = src; break;
        }
        check(t, src); check(old, was); check(r, s);
    }
    R zeros;
    zeros.append(); zeros.insert(0);
    check(zeros, string(2, '\0'));
    const char binary[] = {'a', '\0', 'b'};
    check(R(binary, size_t{0}), "");
    check(zeros.append(binary, size_t{0}), string(2, '\0'));
    check(R(binary, 3), string(binary, 3));

    // 其余成员：两端增删、交换、查找、复制到数组、逆序遍历、比较和输出。
    for (int round = 0; round < 300; ++round) {
        string a(rng() % 40, 'a'), b(rng() % 40, 'a');
        for (char& c : a) c += rng() % 3;
        for (char& c : b) c += rng() % 3;
        R x(a.data(), a.size()), y(b.data(), b.size());
        char c = 'a' + rng() % 4;
        x.push_front(c); a.insert(a.begin(), c); check(x, a);
        x.pop_front(); a.erase(a.begin()); check(x, a);
        if (!a.empty()) { x.pop_back(); a.pop_back(); check(x, a); }
        if (!a.empty()) { x.balance(); check(x, a); }  // 空树上调用 balance 会访问空指针
        assert(x.length() == a.size());
        size_t p = rng() % (a.size() + 1);
        size_t want = a.find(c, p);
        assert(x.find(c, p) == (want == string::npos ? R::npos : want));
        string pat = b.substr(0, rng() % 3);
        if (!pat.empty()) {
            want = a.find(pat, p);
            assert(x.find(pat.c_str(), p) == (want == string::npos ? R::npos : want));
        }
        string buf(a.size(), '?');
        x.copy(buf.data()); assert(buf == a);
        size_t k = rng() % (a.size() - p + 3);
        string part(k, '?');
        size_t got = x.copy(p, k, part.data());
        assert(got == min(k, a.size() - p) && part.substr(0, got) == a.substr(p, got));
        assert(string(x.rbegin(), x.rend()) == string(a.rbegin(), a.rend()));
        int cmp = x.compare(y), ref = a.compare(b);
        assert((cmp < 0) == (ref < 0) && (cmp == 0) == (ref == 0));
        assert((x == y) == (a == b) && (x < y) == (a < b) && (x != y) == (a != b));
        assert((x > y) == (a > b) && (x <= y) == (a <= b) && (x >= y) == (a >= b));
        ostringstream out; out << x; assert(out.str() == a);
        x.swap(y); check(x, b); check(y, a);
        y.clear(); check(y, "");
    }
}
