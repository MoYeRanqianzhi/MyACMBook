#include "../prelude.h"
#include "../../code/geometry/geo.cpp"
#include "../../code/geometry/closest.cpp"
int main() {
    mt19937 g(321);
    for(int t=0;t<1000;t++) {
        vector<Pt> p(g()%42);
        for(auto& q:p) q={t%3 ? int(g()%100)-50 : 0,int(g()%100)-50};
        ll best=-1;
        for(int i=0;i<sz(p);i++) for(int j=0;j<i;j++) {
            Pt v=p[i]-p[j]; ll d=dot(v,v);
            if(best<0 || d<best) best=d;
        }
        assert(closest2(p)==best);
    }
    assert(closest2({{-1000000000,-1000000000},{1000000000,1000000000}})==8000000000000000000LL);
}
