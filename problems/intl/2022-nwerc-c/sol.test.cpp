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

void check(int s, double expected) {
    istringstream out(run(to_string(s)));
    double answer;
    string extra;
    assert((out >> answer) && !(out >> extra));
    assert(abs(answer - expected) <= 1e-6 * max(1.0, expected));
}

int main() {
    ios::sync_with_stdio(false);
    check(11, 2.2360679775);
    check(59, 5.0000000000);
    // 直接检查四角，给平面上每个小格算出它第一次完整进入圆中的半径。
    vector<int> need;
    for (int x = -16; x < 16; ++x) for (int y = -16; y < 16; ++y) {
        int d = 0;
        for (int i : {x, x + 1}) for (int j : {y, y + 1}) d = max(d, i*i + j*j);
        need.push_back(d);
    }
    sort(all(need));
    mt19937 gen(2203);
    for (int rep = 0; rep < 400; ++rep) {
        int s = 1 + gen() % 250;
        check(s, sqrt(need[s]));  // 至少要包含第 s+1 小的格子，重合半径不能去重
    }
}
