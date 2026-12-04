#define main exampleMain
#include "sol.cpp"
#undef main

string run(const string& data) {
    istringstream in(data);
    ostringstream out;
    auto* oldIn = cin.rdbuf(in.rdbuf());
    auto* oldOut = cout.rdbuf(out.rdbuf());
    exampleMain();
    cin.rdbuf(oldIn); cout.rdbuf(oldOut); cin.clear();
    return out.str();
}

void check(const vector<pii>& p, double expected) {
    ostringstream data;
    data << sz(p) << '\n';
    for (auto [x, y] : p) data << x << ' ' << y << '\n';
    istringstream out(run(data.str()));
    double answer;
    string extra;
    assert((out >> answer) && !(out >> extra));
    assert(abs(answer - expected) <= 1e-6 * max(1.0, expected));
}

double brute(vector<pii> p) {
    sort(all(p));
    double ans = 1e100;
    do {
        // 固定访问排列，只看该路线各段的临界角；直接在旋转坐标中计算。
        for (int k = 1; k < sz(p); ++k) {
            double ang = atan2(p[k].second - p[k-1].second, p[k].first - p[k-1].first);
            double c = cos(ang), s = sin(ang), cost = 0;
            for (int j = 1; j < sz(p); ++j) {
                auto [x, y] = p[j];
                x -= p[j-1].first; y -= p[j-1].second;
                cost += abs(x*c + y*s) + abs(y*c - x*s);
            }
            ans = min(ans, cost);
        }
    } while (next_permutation(all(p)));
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    check({{0,1}, {1,2}, {3,0}}, 4.24264068712);
    check({{1,4}, {6,0}, {5,3}, {2,6}}, 11.1566387517);
    check({{0,0}, {1000000,1000000}, {1234,1234}}, sqrt(2.0) * 1e6);
    mt19937 gen(2330);
    for (int rep = 0; rep < 60; ++rep) {
        int n = 2 + gen() % 5;
        set<pii> points;
        while (sz(points) < n) points.emplace(gen() % 11, gen() % 11);
        vector<pii> p(all(points));
        check(p, brute(p));
    }
}
