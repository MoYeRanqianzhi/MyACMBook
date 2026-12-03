#include "../prelude.h"
#include "../../code/string/manacher.cpp"

int main() {
    mt19937 gen(20251030);
    for (int r = 0; r < 200; r++) {
        string s(gen() % 30, 'a');
        for (char& c : s) c = array<char, 3>{'a', '#', char(0xff)}[gen() % 3];
        auto d = manacher(s);
        string t(1, '#');
        for (char c : s) t += c, t += '#';
        assert(t.size() == d.size());
        for (int l = 0; l <= (int)s.size(); l++) {
            for (int r = l; r <= (int)s.size(); r++) {
                string sub = s.substr(l, r - l);
                assert((d[l + r] - 1 >= r - l) == equal(all(sub), sub.rbegin()));
            }
        }
        for (int i = 0; i < (int)t.size(); i++) {
            int k = 1;
            while (k <= i && i + k < (int)t.size() && t[i - k] == t[i + k]) k++;
            assert(d[i] == k);
        }
    }
}
