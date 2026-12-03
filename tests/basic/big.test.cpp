#include "../prelude.h"
#include "../../code/basic/big.cpp"

int main() {
    mt19937_64 gen(532);
    for (int t=0;t<800;++t) {
        ll a=gen()%1000000001, b=gen()%1000000001; int k=1+gen()%INT_MAX;
        Big A("00"+to_string(a)), B(to_string(b));
        assert(A.cmp(B)==(a>b)-(a<b)); assert((A+B).str()==to_string(a+b));
        if (a>=b) assert((A-B).str()==to_string(a-b));
        assert((A*B).str()==to_string(a*b)); assert((A*k).str()==to_string(a*k));
        auto [q,r]=A.divmod(k); assert(q.str()==to_string(a/k) && r==a%k);
    }
    for (int n=1;n<=100;++n) {
        Big x(string(n,'9')), one("1"), p("1"+string(n,'0'));
        assert((x+one).str()==p.str() && (p-one).str()==x.str());
        assert((x*x).str()==string(n-1,'9')+"8"+string(n-1,'0')+"1");
        auto [q,r]=x.divmod(INT_MAX); assert((q*INT_MAX+Big(to_string(r))).cmp(x)==0);
        assert((x*0).str()=="0" && (x-x).str()=="0");
    }
    assert((Big()*Big()).str()=="0");
}
