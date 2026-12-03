#define main exampleMain
#include "../../code/dp/ex-beauty.cpp"
#undef main

string run(const string& input) {
    istringstream in(input); ostringstream out;
    auto* oldIn = cin.rdbuf(in.rdbuf()); auto* oldOut = cout.rdbuf(out.rdbuf());
    assert(exampleMain() == 0);
    cin.rdbuf(oldIn); cout.rdbuf(oldOut); cin.clear();
    return out.str();
}

int main() {
    ios::sync_with_stdio(false); mt19937 g(145);
    for (int t=0;t<100;++t) {
        ostringstream in,want; in<<2<<'\n';
        for (int z=0;z<2;++z) {
            int n=2+g()%6; in<<n<<'\n'; vector<int> p(n),l(n),r(n),a(n);
            for (int i=0;i<n;++i) {
                l[i]=1+g()%5; r[i]=l[i]+g()%3; in<<l[i]<<' '<<r[i]<<'\n';
            }
            for (int i=1;i<n;++i) { p[i]=g()%i; in<<p[i]+1<<' '<<i+1<<'\n'; }
            ll best=0;
            auto dfs=[&](auto& self,int i,ll sum)->void {
                if (i==n) { best=max(best,sum); return; }
                for (a[i]=l[i];a[i]<=r[i];++a[i])
                    self(self,i+1,sum+(i ? abs(a[i]-a[p[i]]) : 0));
            };
            dfs(dfs,0,0); want<<best<<'\n';
        }
        assert(run(in.str())==want.str());
    }
    assert(run("1\n5\n1 1\n1000000000 1000000000\n1 1\n1 1\n1 1\n1 2\n2 3\n2 4\n2 5\n")=="3999999996\n");
}
