#include <ext/rope>
using __gnu_cxx::rope;
using __gnu_cxx::crope;

// rev 是 s 的逆序副本；两棵树中的对应区间正好互为逆序。
template<class T>
void reverseRange(rope<T>& s, rope<T>& rev, size_t l, size_t r) {
    size_t j = s.size() - r, len = r - l;
    auto part = s.substr(l, len);
    s.replace(l, len, rev.substr(j, len));
    rev.replace(j, len, part);
}

void ropeUsage() {
    crope s("ace");
    s.insert(1, 'b'); s.insert(3, crope("d"));  // 现在是 abcde
    s.erase(1, 2);                             // 删去 bc，留下 ade
    crope t = s.substr(1, 2); t.append('!');
    crope u = s + t;                           // adede!
    cout << u[2] << ' ';
    string back(s.begin(), s.end());
    reverse(all(back));
    crope rev(back.data(), back.size());
    reverseRange(s, rev, 0, 2);
    for (char c : s) cout << c;                // 翻转前两项后输出 dae

    int a[] = {3, 1, 4};
    vector<rope<int>> v(3);
    v[0] = rope<int>(a, a + 3);
    for (int i = 1; i < sz(v); ++i) {
        v[i] = v[i - 1];                       // 先共享，再只改当前版本
        v[i].replace(0, 10 * i);
    }
    for (const auto& ver : v) cout << ' ' << ver[0];  // 依次输出 3、10、20
}
