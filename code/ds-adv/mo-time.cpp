struct Change { int pos, before, after; };
struct TimedQuery { int l, r, time; };
vector<int> timedDistinct(vector<int> a,int colors,const vector<Change>& edit,
                          const vector<TimedQuery>& ask) {
    int n=sz(a), b=max(1,int(cbrt(double(n)*n))); vector<int> ord(sz(ask));
    iota(all(ord),0);
    auto key = [&](int i) {
        auto [l,r,t]=ask[i]; return tuple{l/b,r/b,t};
    };
    sort(all(ord),[&](int i,int j) { return key(i)<key(j); });
    vector<int> freq(colors),ans(sz(ask)); int kinds=0,L=0,R=0,T=0;
    auto add = [&](int x) { if (freq[x]++==0) ++kinds; };
    auto del = [&](int x) { if (--freq[x]==0) --kinds; };
    auto set = [&](int p,int x) {
        if (L<=p && p<R) del(a[p]),add(x);
        a[p]=x;  // 位置在窗口外也要改数组，端点以后移到这里时才能读到这一时刻的值
    };
    for (int i : ord) {
        auto [l,r,t]=ask[i];
        while (T<t) { auto e=edit[T++]; set(e.pos,e.after); }
        while (T>t) { auto e=edit[--T]; set(e.pos,e.before); }
        while (L>l) add(a[--L]);
        while (R<r) add(a[R++]);
        while (L<l) del(a[L++]);
        while (R>r) del(a[--R]);
        ans[i]=kinds;
    }
    return ans;
}
