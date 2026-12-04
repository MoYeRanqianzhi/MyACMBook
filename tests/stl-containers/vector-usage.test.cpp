#include "../prelude.h"

// 书中的「常用写法」是一段语句，直接展开在函数体里运行，再检查各变量的值。
int main() {
    istringstream in("4 3\n5 1 5 2\n");
    ostringstream out;
    auto* oldIn = cin.rdbuf(in.rdbuf());
    auto* oldOut = cout.rdbuf(out.rdbuf());
    {
#include "../../code/stl-containers/vector-usage.cpp"
        assert((b == vector<int>{-1, -1, -1, -1}));
        assert((c == vector<int>{3, 1, 2}));
        assert((d == vector<int>{5, 1}));
        assert(sz(g) == 4 && sz(g[3]) == 3 && g[3][2] == 0);
        assert(sz(adj) == 4 && (adj[0] == vector<int>{1}) && adj[1].empty());
        assert((a == vector<int>{2, 4, 10}));
        assert(mx == 10 && sum == 16);
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(out.str() == "5 1 5 2 1\n");
}
