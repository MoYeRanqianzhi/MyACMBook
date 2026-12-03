template <class T> struct SparseTable {
    using Op = function<T(const T&, const T&)>;
    vector<vector<T>> st;
    Op f;
    SparseTable(const vector<T>& a,
                Op op = [](const T& x, const T& y) { return min(x, y); })
        : f(op) {
        int n = a.size(), K = __lg(max(n, 1)) + 1;
        st.assign(K, a);
        for (int k = 1; k < K; k++)
            for (int i = 0; i + (1 << k) <= n; i++)
                st[k][i] = f(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
    }
    T query(int l, int r) const {
        int k = __lg(r - l + 1);
        return f(st[k][l], st[k][r - (1 << k) + 1]);
    }
};
