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

int main() {
    int n; ll k; string s;
    cin >> n >> k >> s;
    ll step = 1 % n, base = 2 % n;
    while (k) {
        if (k & 1) step = step * base % n;
        base = base * base % n;
        k >>= 1;
    }
    for (int i = 0; i < n; i++) cout << s[i * step % n];
    cout << '\n';
    return 0;
}
