#include "../prelude.h"
#include "../../code/stl-containers/string-api.cpp"

int main() {
    mt19937 g(46);
    for (int n = 0; n < 70; ++n) {
        string s; for (int j = 0; j < n; ++j) s.push_back("ab="[g() % 3]);
        int i = 0; while (i < n && s[i] != '=') ++i;
        auto pieces = splitField(s);
        assert(bool(pieces) == (i < n));
        if (pieces) assert(pieces->first.size() == size_t(i) &&
                           pieces->first + '=' + pieces->second == s);
    }
    string s = "ababa"; assert(s.size() == s.length() && !s.empty());
    assert(s.front() == s.at(0) && s.back() == s[4]);
    assert(s.find("aba", 1) == 2 && s.rfind("aba", 1) == 0);
    assert(s.find('b') == 1 && s.rfind('b') == 3 && s.find('q') == string::npos);
    assert(s.find_first_of("cb") == 1 && s.find_last_of("cb") == 3);
    assert(s.find_first_not_of("b") == 0 && s.find_last_not_of("b") == 4);
    assert(s.compare("ac") < 0 && s.starts_with("ab") && s.ends_with("ba"));
    assert(s.find("aba") == 0 && s.rfind("aba") == 2);
    string t = "next"; s.swap(t); assert(s == "next" && t == "ababa");
    s.erase(1); assert(s == "n"); s.swap(t);
    auto saved = s.begin(); s[0] = 'z'; assert(*saved == 'z'); s[0] = 'a';
    try { (void)s.at(s.size()); assert(false); } catch (const out_of_range&) {}
    try { (void)s.substr(s.size()+1); assert(false); } catch (const out_of_range&) {}
    assert(s.substr(5, 8).empty() && s.substr(3) == "ba");
    s.reserve(30); assert(s.capacity() >= 30 && s == "ababa");
    s.assign(2, 'z'); s += "x"; s.append("a"); s.pop_back(); s.resize(4, 'b');
    assert(s == "zzxb"); s.insert(2, "uv"); s.erase(0, 2); s.replace(1, 2, "!");
    assert(s == "u!b"); s.push_back('\0'); s.push_back('z');
    assert(strlen(s.c_str()) == 3 && s.data()[4] == 'z'); s.clear(); assert(s.empty());
}
