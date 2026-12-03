#include "../prelude.h"
#include "../../code/dp/candies.cpp"

int main() {
    mt19937 g(89);
    for (int t=0;t<200;++t) {
        vector<int> a(g()%7); for (int& x:a) x=g()%5; int k=g()%17;
        auto dfs=[&](auto& self,int i,int left)->int {
            if (i==sz(a)) return !left;
            int cnt=0; for (int j=0;j<=min(a[i],left);++j) cnt+=self(self,i+1,left-j);
            return cnt;
        };
        assert(candies(a,k)==dfs(dfs,0,k));
    }
    // 每人 0 或 1 颗，和为 25 的方案数是 C(50,25)。
    assert(candies(vector<int>(50,1),25)==126410606437752LL%MOD);
}
