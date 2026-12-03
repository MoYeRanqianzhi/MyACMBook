#define LOCAL_JUDGE
#include "guess.cpp"

struct Judge : stringbuf {
    int n, secret, left;
    bool done = false, accepted = false;
    istringstream reply;
    Judge(int n, int s) : n(n), secret(s), left(bit_width(unsigned(n-1))),
                          reply(to_string(n)) {}
    int sync() override {  // 选手每次刷新输出都会调用 sync，裁判在这里解析这一行。
        string line = str();
        str("");
        istringstream msg(line);
        char op, extra; int x;
        string ans = "-1";
        if (!done && !line.empty() && line.find('\n') == line.size()-1
                && (msg >> op >> x)
                && !(msg >> extra) && 1 <= x && x <= n) {
            if (op == '?' && left > 0) {
                --left;
                ans = secret <= x ? "1" : "0";
            } else if (op == '!' && x == secret) {
                accepted = done = true;
                ans = "OK";
            }
        }
        if (ans == "-1") { done = true; accepted = false; }
        reply.clear(); reply.str(ans);
        return 0;
    }
};
int main() {
    int n, secret; cin >> n >> secret;
    Judge j(n,secret); ostream wire(&j);
    bool ok = play(j.reply,wire);
    cout << (ok && j.accepted ? "OK" : "WA") << '\n';
    return 0;
}
