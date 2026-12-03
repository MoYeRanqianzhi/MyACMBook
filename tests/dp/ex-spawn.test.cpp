#define main exampleMain
#include "../../code/dp/ex-spawn.cpp"
#undef main

string run(const string& input) {
    istringstream in(input); ostringstream out;
    auto* oldIn = cin.rdbuf(in.rdbuf()); auto* oldOut = cout.rdbuf(out.rdbuf());
    assert(exampleMain() == 0);
    cin.rdbuf(oldIn); cout.rdbuf(oldOut); cin.clear();
    return out.str();
}

int main() {
    ios::sync_with_stdio(false); mt19937 g(125);
    for (int t=0;t<350;++t) {
        int n=1+g()%9,k=1+g()%n; vector<int> a(n);
        for (int i=0;i<100;++i) ++a[g()%n];
        vector<double> total(n); int cnt=0; ostringstream in; in<<n<<' '<<k<<'\n';
        for (int x:a) in<<x<<' ';
        for (int s=0;s<(1<<n);++s) if (__builtin_popcount((unsigned)s)==k) {
            ++cnt;
            for (int i=0;i<n;++i) {
                int j=i; while (!(s>>j&1)) j=(j+1)%n;
                total[j]+=a[i];
            }
        }
        istringstream out(run(in.str()));
        for (double v:total) { double x; assert(out>>x); assert(abs(x-v/cnt)<1e-8); }
        string extra; assert(!(out>>extra));
    }
}
