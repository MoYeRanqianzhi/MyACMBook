struct TwoSat {
    vector<vector<int>> g;
    TwoSat(int n) : g(2*n) {}
    void either(int a,int b) {
        g[a^1].push_back(b); g[b^1].push_back(a);
    }
    optional<vector<int>> solve() const {
        SCC s(g); vector<int> value(sz(g)/2);
        for (int i=0; i<sz(value); ++i) {
            int f=s.comp[2*i], t=s.comp[2*i+1];
            if (t==f) return nullopt;
            // SCC 按出栈顺序编号，拓扑序越靠后的分量编号越小；取编号小的文字为真。
            value[i]=t<f;
        }
        return value;
    }
};
