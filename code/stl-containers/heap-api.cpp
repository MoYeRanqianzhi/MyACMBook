// 先取代价小的；代价相等时先取编号小的。
struct Job { int cost, id; };
struct Later {
    bool operator()(const Job& a, const Job& b) const {
        return tie(a.cost, a.id) > tie(b.cost, b.id);
    }
};
using JobQueue = priority_queue<Job, vector<Job>, Later>;
