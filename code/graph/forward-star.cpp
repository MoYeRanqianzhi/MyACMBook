struct ForwardStar {
    vector<int> head, to, next;
    ForwardStar(int n) : head(n,-1) {}
    void add(int u, int v) {
        next.push_back(head[u]); head[u]=sz(to); to.push_back(v);
    }
    vector<char> reachable(int s) const {
        vector<char> seen(sz(head)); vector<int> stk{s}; seen[s]=1;
        while (!stk.empty()) {
            int u=stk.back(); stk.pop_back();
            for (int e=head[u]; e!=-1; e=next[e]) if (!seen[to[e]]) {
                seen[to[e]]=1; stk.push_back(to[e]);
            }
        }
        return seen;
    }
};
