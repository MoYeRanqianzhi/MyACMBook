#define main exampleMain
#include "../../code/dp/ex-partition.cpp"
#undef main

string run(const string& input) {
    istringstream in(input); ostringstream out;
    auto* oldIn = cin.rdbuf(in.rdbuf()); auto* oldOut = cout.rdbuf(out.rdbuf());
    assert(exampleMain() == 0);
    cin.rdbuf(oldIn); cout.rdbuf(oldOut); cin.clear();
    return out.str();
}

bool possible(const vector<int>& a, int omit) {
    for (int s = 0; s < (1<<sz(a)); ++s) {
        int d=0;
        for (int i=0;i<sz(a);++i) if (i!=omit) d+=(s>>i&1 ? a[i] : -a[i]);
        if (!d) return true;
    }
    return false;
}
int main() {
    ios::sync_with_stdio(false); mt19937 rng(212);
    for (int t=0;t<350;++t) {
        int n=2+rng()%8; vector<int> a(n); ostringstream in; in<<n<<'\n';
        for (int& x:a) { x=1+rng()%12; in<<x<<' '; }
        istringstream out(run(in.str())); int k,id; assert(out>>k);
        if (!possible(a,-1)) assert(k==0);
        else { assert(k==1 && out>>id); assert(id>=1 && id<=n && !possible(a,id-1)); }
        string extra; assert(!(out>>extra));
    }
}
