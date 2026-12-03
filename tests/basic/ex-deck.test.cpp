#define main exampleMain
#include "../../code/basic/ex-deck.cpp"
#undef main

string run(const string& input) {
    istringstream in(input); ostringstream out;
    auto* oldIn = cin.rdbuf(in.rdbuf()); auto* oldOut = cout.rdbuf(out.rdbuf());
    assert(exampleMain() == 0);
    cin.rdbuf(oldIn); cout.rdbuf(oldOut); cin.clear();
    return out.str();
}

int main() {
    ios::sync_with_stdio(false); mt19937 g(61);
    for (int t=0;t<700;++t) {
        int n=1+g()%10; vector<int> a(n); ostringstream input; input<<n<<'\n';
        for (int& x:a) { x=1+g()%5; input<<x<<' '; }
        bool ok=false;
        for (int i=0;i<n;++i) for (int j=i;j<n;++j) {
            auto at = [&](int k) { return a[i <= k && k <= j ? i + j - k : k]; };
            bool sorted = true;
            for (int k = 1; k < n; ++k) sorted &= at(k - 1) <= at(k);
            ok |= sorted;
        }
        istringstream out(run(input.str())); string first, extra; assert(out>>first);
        if (!ok) assert(first=="impossible");
        else {
            int l=stoi(first),r; assert(out>>r); assert(1<=l && l<=r && r<=n);
            reverse(a.begin()+l-1,a.begin()+r); assert(is_sorted(all(a)));
        }
        assert(!(out>>extra));
    }
}
