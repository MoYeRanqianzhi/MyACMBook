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
            last=*it;  // 取最早的位置，给后面的字节留下最长的文本
        }
        return true;
    }
};
