#include <bits/stdc++.h>
using namespace std;
using ll = long long;

mt19937_64 rng;
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }
vector<int> randPerm(int n) {  // 1..n 的随机排列
    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    shuffle(p.begin(), p.end(), rng);
    return p;
}
vector<pair<int, int>> randTree(int n) {  // 1..n 上的随机树，返回 n-1 条边
    auto id = randPerm(n);
    vector<pair<int, int>> e;
    for (int i = 2; i <= n; i++) e.push_back({id[i - 1], id[rnd(1, i - 1) - 1]});
    shuffle(e.begin(), e.end(), rng);
    return e;
}
string randStr(int n, char lo = 'a', char hi = 'z') {
    string s(n, lo);
    for (auto& c : s) c = char(rnd(lo, hi));
    return s;
}

int main(int argc, char** argv) {
    rng.seed(argc > 1 ? atoll(argv[1]) : 1);
    int n = rnd(1, 10);  // 对拍用小数据，出错时容易看出问题
    printf("%d\n", n);
    for (int i = 0; i < n; i++) printf("%lld%c", rnd(1, 100), " \n"[i == n - 1]);
    return 0;
}
