#define main exampleMain
#include "../../code/string/ex-pal-ends.cpp"
#undef main

int main() {
    mt19937 rng(74091);
    for (int z = 0; z < 300; z++) {
        vector<string> words{"a", "aaaa", "abcbac", "abccba"};
        for (int j = 0; j < 4; j++) {
            string s(1 + rng() % 15, 'a');
            for (char& c : s) c += rng() % 3;
            words.push_back(s);
        }
        ostringstream input; input << words.size() << '\n';
        for (auto& s : words) input << s << '\n';
        istringstream in(input.str()); ostringstream out;
        auto* ci = cin.rdbuf(in.rdbuf()); auto* co = cout.rdbuf(out.rdbuf());
        exampleMain(); cin.rdbuf(ci); cout.rdbuf(co); cin.clear();
        istringstream answers(out.str());
        for (const string& s : words) {
            set<string> best;
            for (int i = 0; i <= sz(s); i++) for (int j = i; j <= sz(s); j++) {
                string x = s.substr(0, i) + s.substr(j);
                if (!equal(all(x), x.rbegin())) continue;
                if (!best.empty() && best.begin()->size() < x.size()) best.clear();
                if (best.empty() || best.begin()->size() == x.size()) best.insert(x);
            }
            string line; assert(getline(answers, line) && best.count(line));
        }
        string extra; assert(!getline(answers, extra));
    }
}
