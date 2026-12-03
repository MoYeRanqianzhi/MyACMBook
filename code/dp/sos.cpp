void sos(vector<ll>& f, bool supersets = false) {
    for (int bit = 1; bit < sz(f); bit <<= 1)
        for (int s = 0; s < sz(f); ++s) {
            if (!supersets && (s & bit)) f[s] += f[s ^ bit];
            if (supersets && !(s & bit)) f[s] += f[s ^ bit];
        }
}
