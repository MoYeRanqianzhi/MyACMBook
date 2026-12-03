vector<ll> rangePower(const vector<int>& a,const vector<pii>& ask) {
    int n=sz(a), b=max(1,int(sqrt(n))); vector<int> val=a, id(n),ord(sz(ask));
    sort(all(val)); val.erase(unique(all(val)),val.end());
    for (int i=0; i<n; ++i) id[i]=lower_bound(all(val),a[i])-val.begin();
    iota(all(ord),0);
    sort(all(ord),[&](int i,int j) {
        return pii(ask[i].first/b,ask[i].second)<pii(ask[j].first/b,ask[j].second);
    });
    vector<int> freq(sz(val)); vector<ll> ans(sz(ask)); ll best=0;
    auto add = [&](int p) { best=max(best,ll(a[p])*++freq[id[p]]); };
    int block=-1, base=0, R=0;
    for (int i : ord) {
        auto [l,r]=ask[i];
        if (l/b!=block) {
            while (R>base) --freq[id[--R]];
            block=l/b; base=R=min(n,block*b+b); best=0;
        }
        if (r<=base) {  // 短询问排在本组最前，这时本块的永久部分还是空的
            for (int p=l; p<r; ++p) add(p);
            ans[i]=best;
            for (int p=l; p<r; ++p) --freq[id[p]];
            best=0; continue;
        }
        while (R<r) add(R++);
        ll old=best;
        for (int p=base; p>l;) add(--p);
        ans[i]=best;
        for (int p=l; p<base; ++p) --freq[id[p]];
        best=old;
    }
    return ans;
}
