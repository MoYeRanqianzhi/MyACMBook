ll weightedJobs(vector<tuple<int,int,ll>> jobs) {
    sort(all(jobs));  // 每项按 (结束, 开始, 收益) 存，先按结束时间排序
    vector<int> end; vector<ll> f{0};
    for (auto [r,l,w] : jobs) {
        int p=upper_bound(all(end),l)-end.begin();
        f.push_back(max(f.back(),f[p]+w));
        end.push_back(r);
    }
    return f.back();
}
