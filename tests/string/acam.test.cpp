#include "../prelude.h"
#include "../../code/string/acam.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

string randAb(int n) {
    string s(n, 'a');
    for (auto& c : s) c = char('a' + rnd(0, 1));
    return s;
}

int main() {
    for (int r = 0; r < 200; r++) {
        ACAM ac;
        vector<string> pats;
        vector<int> ends;
        for (int i = rnd(0, 6); i--;) pats.push_back(randAb(rnd(1, 4))), ends.push_back(ac.add(pats.back()));
        ac.build();
        string text = randAb(rnd(0, 40));
        vector<int> cnt(ac.nx.size());
        int u = 0;
        for (char ch : text) cnt[u = ac.nx[u][ch - 'a']]++;
        for (int i = (int)ac.order.size() - 1; i >= 0; i--) cnt[ac.fail[ac.order[i]]] += cnt[ac.order[i]];
        for (size_t i = 0; i < pats.size(); i++) {
            int want = 0;
            for (size_t j = 0; j + pats[i].size() <= text.size(); j++)
                want += text.compare(j, pats[i].size(), pats[i]) == 0;
            assert(cnt[ends[i]] == want);
        }
    }
}
