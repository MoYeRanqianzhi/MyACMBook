#include "../prelude.h"
#include "../../code/dp/digits.cpp"

int main() {
    mt19937 rng(94);
    for (int t=0;t<300;++t) {
        int x=rng()%1600,mod=1+rng()%8,target=rng()%mod,banned=rng()%10; bool zero=rng()%2;
        auto step=[&](int s,int d){return d==banned ? -1 : (s+d)%mod;};
        auto accept=[&](int s,bool on){return on ? s==target : zero;};
        int cnt=zero;
        for (int j=1;j<=x;++j) {
            int sum=0; bool ok=true; for (char c:to_string(j)) { sum+=c-'0'; ok &= c-'0'!=banned; }
            cnt+=ok && sum%mod==target;
        }
        assert(digitCount(x,mod,0,step,accept)==cnt);
    }
    auto pass=[](int,int){return 0;}; auto pos=[](int,bool on){return on;};
    assert(digitCount(-1,1,0,pass,pos)==0 && digitCount(0,1,0,pass,pos)==0);
    assert(digitCount(LLONG_MAX,1,0,pass,pos)==LLONG_MAX);
}
