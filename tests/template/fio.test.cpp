#include "../prelude.h"
#include "../../code/template/fio.cpp"

int main() {
    mt19937_64 gen(20251030);
    vector<ll> ns{LLONG_MAX, -LLONG_MAX, 0, 1, -1};
    for (int i = 0; i < 5000; i++) ns.push_back(ll(gen() % 2000000000000ULL) - 1000000000000LL);
    // 同一缓冲区多次填满，且有数字与字符串跨越缓冲区边界。
    string large((1 << 16) + 10, 'a');
    {
        ofstream input("fio.in", ios::binary);
        for (ll x : ns) input << " \t\n" << x;
        input << "\r\n" << large << " x -170141183460469231731687303715884105727";
        assert(input);
    }
    assert(freopen("fio.in", "rb", stdin) != nullptr);
    for (ll expected : ns) {
        ll x;
        fin >> x;
        assert(x == expected);
    }
    string s;
    char c;
    __int128 i;
    fin >> s >> c >> i;
    assert(s == large && c == 'x');
    const __int128 big = ((__int128{1} << 126) - 1) * 2 + 1;
    assert(i == -big);
    assert(fin.gc() == -1);
}
