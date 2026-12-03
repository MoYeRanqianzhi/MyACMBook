#include "../prelude.h"
#include "../../code/stl-library/convert-api.cpp"

int main() {
    mt19937_64 g(107);
    vector<ll> cases = {LLONG_MIN, -1, 0, 1, LLONG_MAX};
    for (int i = 0; i < 250; ++i) cases.push_back(ll(g()));
    for (ll x : cases) {
        ostringstream out; out << x; string s = out.str();
        assert(s == to_string(x) && parseDecimal(s) == x);
        assert(!parseDecimal(s+"a") && !parseDecimal(" "+s));
        istringstream in(s + ",foo,bar"); ll got; string t; in >> got;
        assert(got == x); getline(in,t,','); assert(t.empty());
        getline(in,t,','); assert(t == "foo");
    }
    for (string s : {"", "+", "-", "7 ", "9223372036854775808", "-9223372036854775809"})
        assert(!parseDecimal(s));
    stringstream ss("bad"); int x; ss >> x; assert(ss.fail());
    ss.clear(); ss.str("42"); ss >> x; assert(x == 42 && !ss.fail());
    size_t p; assert(stoi("12kg") == 12 && stoi("  -f!", &p, 16) == -15 && p == 4);
    assert(stoll("010", &p, 0) == 8 && p == 3 && parseDecimal("+05") == 5);
    assert(stod("1.25z", &p) == 1.25 && p == 4);
    try { (void)stod("bad"); assert(false); } catch (const invalid_argument&) {}
    try { (void)stod("1e9999"); assert(false); } catch (const out_of_range&) {}
}
