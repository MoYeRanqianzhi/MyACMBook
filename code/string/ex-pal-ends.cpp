#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
#define all(x) (x).begin(), (x).end()
#define sz(x) int((x).size())

const int INF = 0x3f3f3f3f;
const ll LINF = 0x3f3f3f3f3f3f3f3fLL;
const int MOD = 1000000007;

vector<int> manacher(const string& s) {
    string t = "#";
    for (char c : s) t += c, t += '#';
    int n = t.size();
    vector<int> d(n);
    for (int i = 0, l = 0, r = -1; i < n; i++) {
        int k = i > r ? 1 : min(d[l + r - i], r - i + 1);
        while (i - k >= 0 && i + k < n && t[i - k] == t[i + k]) k++;
        d[i] = k--;
        if (i + k > r) l = i - k, r = i + k;
    }
    return d;
}

int main() {
    int cases; cin >> cases;
    while (cases--) {
        string s; cin >> s;
        int l = 0, r = sz(s);
        while (r - l >= 2 && s[l] == s[r - 1]) l++, r--;
        string mid = s.substr(l, r - l);
        auto d = manacher(mid);
        int left = 0, right = 0;
        for (int i = 0; i < sz(d); i++) {
            int len = d[i] - 1;
            if (i - len == 0) left = max(left, len);
            if (i + len == 2 * sz(mid)) right = max(right, len);
        }
        // 原串只能删去中间连续的一段，所以在 mid 中只能保留一个前缀或一个后缀。
        string keep = left >= right ? mid.substr(0, left) : mid.substr(sz(mid) - right);
        cout << s.substr(0, l) << keep << s.substr(r) << '\n';
    }
    return 0;
}
