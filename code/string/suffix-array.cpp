struct SuffixArray {
    vector<int> sa, rk, height;
    SuffixArray(const string& s) {
        int n = sz(s), m = n + 1;
        vector<int> a(m), rank(m), from(m), next(m), cnt(max(m, 257));
        // 把字节映到 1..256，末尾另放一个唯一最小的 0。
        for (int i = 0; i < n; i++) rank[i] = (unsigned char)s[i] + 1;
        int classes = 257;
        for (int x : rank) cnt[x]++;
        partial_sum(cnt.begin(), cnt.begin() + classes, cnt.begin());
        for (int i = m - 1; i >= 0; i--) a[--cnt[rank[i]]] = i;
        for (int w = 1; w < m; w *= 2) {
            // a 已按长为 w 的排名排好。把每个起点减去 w，得到的顺序已按第二段排好，
            // 再按第一段做一次稳定的计数排序即可。
            for (int i = 0; i < m; i++) from[i] = (a[i] - w + m) % m;
            fill(cnt.begin(), cnt.begin() + classes, 0);
            for (int x : from) cnt[rank[x]]++;
            partial_sum(cnt.begin(), cnt.begin() + classes, cnt.begin());
            for (int i = m - 1; i >= 0; i--) a[--cnt[rank[from[i]]]] = from[i];
            classes = 1;
            next[a[0]] = 0;
            for (int i = 1; i < m; i++) {
                int x = a[i - 1], y = a[i];
                if (rank[x] != rank[y] || rank[(x + w) % m] != rank[(y + w) % m])
                    classes++;
                next[y] = classes - 1;
            }
            rank.swap(next);
            if (classes == m) break;
        }
        sa.assign(a.begin() + 1, a.end());  // 丢掉只含末尾标记的后缀
        rk.resize(n); height.resize(n);
        for (int i = 0; i < n; i++) rk[sa[i]] = i;
        for (int i = 0, h = 0; i < n; i++) {
            if (rk[i] == 0) { h = 0; continue; }
            int j = sa[rk[i] - 1];
            while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
            height[rk[i]] = h;
            if (h) h--;  // 下一个后缀少了首字节，公共前缀最多缩短 1
        }
    }
};
