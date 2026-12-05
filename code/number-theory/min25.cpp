// 模运算用前面的 ModInt；质数个数单独用 ll 保存，不取模。
struct Min25 {
    using Z = ModInt<MOD>;
    ll n;
    int root;
    vector<ll> val;
    vector<int> small, large, primes;

    explicit Min25(ll n) : n(n) {
        assert(1 <= n && n <= 100000000000LL);
        root = sqrtl(n);
        while (1LL * (root + 1) * (root + 1) <= n) ++root;
        while (1LL * root * root > n) --root;
        small.resize(root + 1); large.resize(root + 1);
        for (ll l = 1, v; l <= n; l = n / v + 1) {
            v = n / l;
            (v <= root ? small[v] : large[n / v]) = sz(val);
            val.push_back(v);  // 商从大到小排列，val[0] 就是 n
        }
        vector<bool> marked(root + 1);
        for (int p = 2; p <= root; ++p) if (!marked[p]) {
            primes.push_back(p);
            for (ll j = 1LL * p * p; j <= root; j += p) marked[j] = true;
        }
    }
    int id(ll v) const { return v <= root ? small[v] : large[n / v]; }

    // weight(p) 给出 p 的 k 次方，init(v) 给出 2 到 v 的 k 次方之和。
    template<class Weight, class Init>
    auto primeTable(Weight weight, Init init) const {
        vector<decltype(init(n))> g;
        for (ll v : val) g.push_back(init(v));
        for (ll p : primes) {
            auto w = weight(p), before = g[small[p - 1]];
            for (int i = 0; val[i] >= p * p; ++i)
                g[i] -= w * (g[id(val[i] / p)] - before);
        }
        return g;
    }
    auto counts() const {
        return primeTable([](ll) { return 1LL; }, [](ll v) { return v - 1; });
    }
    static Z triangle(ll v) {
        ll a = v % MOD;  // 先取模，再求相邻两数之积的一半
        return Z(a * (a + 1) / 2 - 1);
    }
    auto primeSums() const { return primeTable([](ll p) { return Z(p); }, triangle); }

    // g 是 f 在质数处的前缀和；power(p, e, q) 返回 f(p^e)，其中 q = p^e。
    template<class Power>
    Z sum(const vector<Z>& g, Power power) const {
        auto dfs = [&](auto&& self, ll v, int j) -> Z {
            Z ans = g[id(v)];
            if (j) ans -= g[small[primes[j - 1]]];  // 只保留大于上一个质因子的质数
            for (int i = j; i < sz(primes); ++i) {
                ll p = primes[i];
                if (p * p > v) break;
                ll q = p;
                for (int e = 1; q <= v / p; ++e, q *= p) {
                    ans += power(p, e, q) * self(self, v / q, i + 1);
                    ans += power(p, e + 1, q * p);  // 没有其他质因子的纯质数幂
                }
            }
            return ans;
        };
        return Z(1) + dfs(dfs, n, 0);
    }
};
