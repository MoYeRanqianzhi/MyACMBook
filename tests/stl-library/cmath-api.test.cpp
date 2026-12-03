#include "../prelude.h"
#include "../../code/stl-library/cmath-api.cpp"

int main() {
    mt19937_64 g(102);
    vector<ll> cases = {0, 1, 2, 3, LLONG_MAX};
    for (ll k : {2LL, 94906265LL, 3037000499LL})
        for (int d : {-1, 0, 1}) cases.push_back(k*k+d);
    for (int i = 0; i < 200; ++i) cases.push_back(ll(g() >> 1));
    for (ll n : cases) {
        ll r = floorRoot(n); assert(r >= 0 && (__int128)r*r <= n);
        assert((__int128)(r+1)*(r+1) > n);
    }
    auto close = [](double x, double y) { return fabs(x-y) < 1e-10; };
    assert(abs(-8) == 8 && fabs(-2.5) == 2.5);
    assert(floor(-1.2) == -2 && ceil(-1.2) == -1 && trunc(-1.2) == -1);
    assert(round(-2.5) == -3 && llround(2.5) == 3);
    assert(sqrt(4.) == 2 && close(cbrt(-8.),-2) && hypot(3.,4.) == 5);
    assert(close(pow(2.,3.),8) && close(log(exp(2.)),2));
    assert(close(log2(16.),4) && close(log10(100.),2));
    double angle = numbers::pi/6;
    assert(close(sin(angle),0.5) && close(cos(angle),sqrt(3.)/2));
    assert(close(tan(angle),1/sqrt(3.)) && close(asin(0.5),angle));
    assert(close(acos(0.5),2*angle) && close(atan2(1.,-1.),numbers::pi*0.75));
    assert(fmod(-5.5,2.) == -1.5 && isfinite(angle) && !isfinite(HUGE_VAL));
    assert(close(atan(1.), numbers::pi/4));
    assert(fabs(expm1(log1p(1e-16)) - 1e-16) < 1e-30);
    assert(isnan(numeric_limits<double>::quiet_NaN()));
}
