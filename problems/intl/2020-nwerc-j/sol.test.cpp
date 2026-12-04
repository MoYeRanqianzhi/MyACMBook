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

vector<int> line(istream& out) {
    string s;
    assert(getline(out, s));
    istringstream in(s);
    vector<int> a;
    for (string token; in >> token;) {
        istringstream value(token);
        int x;
        assert((value >> x) && value.eof());
        a.push_back(x);
    }
    return a;
}

void check(int n, const vector<pii>& edges) {
    ostringstream data;
    data << n << ' ' << sz(edges) << '\n';
    vector<vector<bool>> adj(n + 1, vector<bool>(n + 1));
    for (auto [a, b] : edges) {
        adj[a][b] = adj[b][a] = true;
        data << a << ' ' << b << '\n';
    }
    istringstream out(run(data.str()));
    auto h = line(out), path = line(out), a = line(out), b = line(out);
    string extra;
    assert(!(out >> extra) && sz(h) == 2 && h[0] == sz(path) && !path.empty());
    assert(h[1] == sz(a) && sz(a) == sz(b));
    vector<int> freq(n + 1);
    for (const auto* group : {&path, &a, &b}) for (int v : *group)
        assert(1 <= v && v <= n && ++freq[v] == 1);
    assert(count(all(freq), 1) == n);
    for (int i = 1; i < sz(path); ++i) assert(adj[path[i-1]][path[i]]);
    for (int x : a) for (int y : b) assert(!adj[x][y]);
}

int main() {
    ios::sync_with_stdio(false);
    check(3, {{3,1}, {2,1}});
    check(4, {{1,3}, {2,3}, {3,4}});
    check(7, {{1,2}, {2,3}, {4,2}, {2,5}, {4,5}, {6,7}, {7,2}});
    check(1, {});
    mt19937 gen(2010);
    for (int rep = 0; rep < 400; ++rep) {
        int n = 1 + gen() % 25;
        vector<pii> edges;
        for (int v = 2; v <= n; ++v) {
            int parent = 1 + gen() % (v - 1);
            for (int u = 1; u < v; ++u)
                if (u == parent || gen() % 5 == 0) edges.emplace_back(u, v);
        }
        shuffle(all(edges), gen);
        check(n, edges);
    }
}
