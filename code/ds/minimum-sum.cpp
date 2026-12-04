ll minimumSum(const vector<ll>& a) {
    vector<int> st;
    ll ans = 0;
    for (int r = 0; r <= sz(a); ++r) {
        while (!st.empty() && (r == sz(a) || a[st.back()] >= a[r])) {
            int i = st.back(); st.pop_back();
            int l = st.empty() ? -1 : st.back();  // 栈顶是左边最近的严格更小值的位置
            ans += a[i] * (i - l) * (r - i);
        }
        if (r < sz(a)) st.push_back(r);
    }
    return ans;
}
