struct MinHull {
    struct Line { ll m, b; };
    deque<Line> q;
    using Wide = __int128;
    void add(ll m, ll b) {  // 斜率非增；同斜率只保留较低的线
        if (!q.empty() && q.back().m == m) {
            if (q.back().b <= b) return;
            q.pop_back();
        }
        while (sz(q) >= 2) {
            auto a = q[sz(q) - 2], c = q.back();
            if ((Wide(c.b) - a.b) * (c.m - Wide(m))
                < (Wide(b) - c.b) * (a.m - Wide(c.m))) break;
            q.pop_back();  // 交点顺序颠倒，中间那条线在任何位置都不是唯一最优
        }
        q.push_back({m, b});
    }
    Wide get(ll x) {  // 查询的横坐标非降，队列不能为空
        auto val = [x](Line l) { return Wide(l.m) * x + l.b; };
        while (sz(q) >= 2 && val(q[1]) <= val(q[0])) q.pop_front();
        return val(q.front());
    }
};
