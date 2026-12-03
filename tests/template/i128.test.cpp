#include "../prelude.h"
#include "../../code/template/i128.cpp"

int main() {
    mt19937_64 gen(20251030);
    vector<string> digits{"0", "1", "-1", "170141183460469231731687303715884105727",
                          "-170141183460469231731687303715884105727"};
    for (int r = 0; r < 500; r++) {
        string s(1, char('1' + gen() % 9));
        int len = 1 + gen() % 38;
        while ((int)s.size() < len) s += char('0' + gen() % 10);
        if (gen() & 1) s.insert(s.begin(), '-');
        digits.push_back(s);
    }
    string data;
    for (const auto& s : digits) data += s + "\n";
    istringstream in(data);
    ostringstream out;
    auto* oldIn = cin.rdbuf(in.rdbuf());
    auto* oldOut = cout.rdbuf(out.rdbuf());
    // 用每段最多 18 位的 long long 作参照，避免用同一逐位算法验证读取。
    const __int128 big = ((__int128{1} << 126) - 1) * 2 + 1;
    for (const auto& s : digits) {
        size_t sign = s[0] == '-';
        string mag = s.substr(sign);
        __int128 want = 0;
        if (mag.size() == 39) want = big;
        else {
            for (size_t i = 0; i < mag.size(); i += 18) {
                string part = mag.substr(i, 18);
                for (size_t j = 0; j < part.size(); j++) want *= 10;
                want += stoll(part);
            }
        }
        __int128 got = read128();
        assert(got == (sign ? -want : want));
        print128(got);
        cout << '\n';
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(out.str() == data);
}
