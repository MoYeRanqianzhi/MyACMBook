struct Counts {
    vector<vector<ll>> choose, cycle, group;
    vector<ll> cat, bell, der, part;
    Counts(int n, int m) : choose(n + 1, vector<ll>(n + 1)), cycle(choose),
        group(choose), cat(n + 1), bell(n + 1), der(n + 1), part(n + 1) {
        choose[0][0] = cycle[0][0] = group[0][0] = 1 % m;
        cat[0] = bell[0] = der[0] = part[0] = 1 % m;
        for (int i = 1; i <= n; i++) {
            choose[i][0] = 1 % m;
            for (int k = 1; k <= i; k++) {
                choose[i][k] = (choose[i-1][k-1] + choose[i-1][k]) % m;
                // 第 i 个元素单独成环（组），或插到前面某个元素后（加入某个组）。
                cycle[i][k] = (cycle[i-1][k-1] + (i-1) * cycle[i-1][k]) % m;
                group[i][k] = (group[i-1][k-1] + k * group[i-1][k]) % m;
                bell[i] = (bell[i] + group[i][k]) % m;
                cat[i] = (cat[i] + cat[k-1] * cat[i-k]) % m;
            }
            if (i >= 2) der[i] = (i-1) * ((der[i-1]+der[i-2]) % m) % m;
            // 部件大小 i 从小到大枚举，j 正序更新，大小为 i 的部件就能重复使用。
            for (int j = i; j <= n; j++) part[j] = (part[j] + part[j-i]) % m;
        }
    }
};
