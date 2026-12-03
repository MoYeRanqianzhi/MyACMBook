template <class T> int lis(const vector<T>& a) {
    vector<T> d;
    for (const T& x : a) {
        auto it = lower_bound(d.begin(), d.end(), x);
        if (it == d.end()) d.push_back(x);
        else *it = x;
    }
    return d.size();
}
