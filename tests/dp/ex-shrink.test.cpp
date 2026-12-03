#define main exampleMain
#include "../../code/dp/ex-shrink.cpp"
#undef main

string run(const string& input) {
    istringstream in(input); ostringstream out;
    auto* oldIn = cin.rdbuf(in.rdbuf()); auto* oldOut = cout.rdbuf(out.rdbuf());
    assert(exampleMain() == 0);
    cin.rdbuf(oldIn); cout.rdbuf(oldOut); cin.clear();
    return out.str();
}

int brute(const vector<int>& a) {
    int best=sz(a);
    for (int i=1;i<sz(a);++i) if (a[i]==a[i-1]) {
        vector<int> next;
        for (int j=0;j<sz(a);++j) if (j!=i) next.push_back(a[j]+(j==i-1));
        best=min(best,brute(next));
    }
    return best;
}
int main() {
    ios::sync_with_stdio(false); mt19937 rng(210);
    for (int t=0;t<500;++t) {
        int n=1+rng()%9; vector<int> a(n); ostringstream in; in<<n<<'\n';
        for (int& x:a) { x=1+rng()%4; in<<x<<' '; }
        assert(run(in.str())==to_string(brute(a))+"\n");
    }
}
