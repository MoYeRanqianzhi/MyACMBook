struct SubseqIndex {
    array<vector<int>,256> pos;
    SubseqIndex(const string& s) {
        for (int i=0; i<sz(s); ++i) pos[(unsigned char)s[i]].push_back(i);
    }
    bool has(const string& q) const {
        int last=-1;
        for (unsigned char c : q) {
            const auto& p=pos[c]; auto it=upper_bound(all(p),last);
            if (it==p.end()) return false;
            last=*it;  // 尽量早地匹配这一字节，给后面留下最长的后缀
        }
        return true;
    }
};
