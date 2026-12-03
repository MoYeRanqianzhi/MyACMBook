#include "../prelude.h"
#include "../../code/dp/strings.cpp"

int main() {
    mt19937 g(181);
    for (int t=0;t<240;++t) {
        string a(g()%6,'a'),b(g()%6,'a');
        for (char& x:a) x+=g()%2;
        for (char& x:b) x+=g()%2;
        int best=0;
        for (int s=0;s<(1<<sz(a));++s) {
            string v; for (int i=0;i<sz(a);++i) if (s>>i&1) v+=a[i];
            int k=0; for (char x:b) if (k<sz(v) && x==v[k]) ++k;
            if (k==sz(v)) best=max(best,k);
        }
        assert(lcs(a,b)==best);
        // 在所有短二进制串上逐层试一次插入、删除和替换。
        int len=max(sz(a),sz(b)); queue<string> q; q.push(a); map<string,int> d{{a,0}};
        while (!d.count(b)) {
            auto s=q.front(); q.pop();
            auto push=[&](string v){ if (!d.count(v)) { d[v]=d[s]+1; q.push(v); } };
            for (int i=0;i<=sz(s);++i) for (char x:{'a','b'}) {
                if (sz(s)<len) push(s.substr(0,i)+x+s.substr(i));
                if (i<sz(s)) {
                    push(s.substr(0,i)+s.substr(i+1)); push(s.substr(0,i)+x+s.substr(i+1));
                }
            }
        }
        assert(editDistance(a,b)==d[b]);
    }
}
