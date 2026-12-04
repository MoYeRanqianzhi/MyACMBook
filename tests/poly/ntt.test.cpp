#include "../prelude.h"
#include "../../code/poly/ntt.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

int main() {
    // 单项的整数乘积是 2p-2，NTT 返回的只是余数 p-2。
    assert(multiply({NTT_MOD - 1}, {2}) == vector<int>{NTT_MOD - 2});
    // 逐个验证表中的质数、原根和可用的最大二进制变换长度。
    for (auto [p,g,s] : vector<tuple<int,int,int>>{
        {167772161,3,25},{469762049,3,26},{998244353,3,23},{1004535809,3,21}}) {
        for (int d = 2; d <= p/d; d++) assert(p%d);
        auto pow = [&](ll e) { ll a=g,r=1; for(;e;e>>=1,a=a*a%p) if(e&1) r=r*a%p; return r; };
        assert(countr_zero((unsigned)(p-1)) == s && pow(p-1) == 1);
        int k=p-1; for (int d=2;d<=k/d;d++) if(k%d==0) {
            assert(pow((p-1)/d)!=1); while(k%d==0) k/=d;
        }
        if(k>1) assert(pow((p-1)/k)!=1);
    }
    for (int r = 0; r < 200; r++) {
        int n = rnd(0, 40), m = rnd(0, 40);
        vector<int> a(n), b(m);
        for (auto& x : a) x = rnd(0, NTT_MOD - 1);
        for (auto& x : b) x = rnd(0, NTT_MOD - 1);
        vector<int> want(n && m ? n + m - 1 : 0);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) want[i + j] = int((want[i + j] + 1LL * a[i] * b[j]) % NTT_MOD);
        assert(multiply(a, b) == want);
    }
}
