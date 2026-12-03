#define main exampleMain
#include "../../code/basic/ex-canvas.cpp"
#undef main

string run(const string& input) {
    istringstream in(input); ostringstream out;
    auto* oldIn = cin.rdbuf(in.rdbuf()); auto* oldOut = cout.rdbuf(out.rdbuf());
    assert(exampleMain() == 0);
    cin.rdbuf(oldIn); cout.rdbuf(oldOut); cin.clear();
    return out.str();
}

int main() {
    ios::sync_with_stdio(false); mt19937 g(21);
    for (int t=0;t<400;++t) {
        int n=1+g()%5; vector<pii> a; set<int> old; ostringstream input; input<<n<<'\n';
        int x=0;
        for (int i=0;i<n;++i) {
            x+=g()%2; a.push_back({x,x+10}); input<<x<<' '<<x+10<<'\n'; x+=10;
        }
        for (int i=0;i<=x+1;++i) if (g()%8==0) old.insert(i);
        input<<sz(old)<<'\n'; for (int y:old) input<<y<<' ';
        // 穷举每个公共端点是否新增夹子。其余位置各只能满足一块画布。
        vector<int> shared;
        for (int i=1;i<n;++i) if (a[i-1].second==a[i].first && !old.count(a[i].first))
            shared.push_back(a[i].first);
        int best=INF;
        for (int s=0;s<(1<<sz(shared));++s) {
            auto placed=old; int cost=0;
            for (int i=0;i<sz(shared);++i) if (s>>i&1) { placed.insert(shared[i]); ++cost; }
            bool ok=true;
            for (auto [l,r]:a) {
                int cnt=distance(placed.lower_bound(l),placed.upper_bound(r));
                if (cnt>2) ok=false;
                cost+=2-cnt;
            }
            if (ok) best=min(best,cost);
        }
        istringstream out(run(input.str())); string first,extra; assert(out>>first);
        if (best==INF) assert(first=="impossible");
        else {
            assert(stoi(first)==best);
            for (int i=0,y;i<best;++i) { assert(out>>y); assert(old.insert(y).second); }
            for (auto [l,r]:a) assert(distance(old.lower_bound(l),old.upper_bound(r))==2);
        }
        assert(!(out>>extra));
    }
}
