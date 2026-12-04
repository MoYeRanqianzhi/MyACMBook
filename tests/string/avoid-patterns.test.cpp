#include "../prelude.h"
#include "../../code/string/acam.cpp"
#include "../../code/string/avoid-patterns.cpp"

int main() {
    mt19937 rng(13152);
    for (int rep=0;rep<270;++rep) {
        int k=1+rng()%3,len=rng()%7;vector<string> pat(rng()%7);
        for (auto& p:pat) {p.resize(1+rng()%4);for (char& c:p) c='a'+rng()%k;}
        int ans=0;
        auto enumerate=[&](auto&& self,string s)->void {
            if (sz(s)==len) {
                for (auto& p:pat) if (s.find(p)!=string::npos) return;
                ++ans;return;
            }
            for (int c=0;c<k;++c) self(self,s+char('a'+c));
        };
        enumerate(enumerate,{});assert(avoidPatterns(pat,len,k)==ans);
    }
    assert(avoidPatterns({"b","aba"},2,2)==1);
    assert(avoidPatterns({},32,2)==(1LL<<32)%MOD);
    // 多个状态上的方案数都接近 MOD，最后求和时也要逐次取模。
    assert(avoidPatterns({"abba","baa","aabb"},365,2)==335981385);
}
