#include <bits/stdc++.h>
using namespace std;

bool play(istream& in, ostream& out) {
    int n;
    if (!(in >> n)) return false;
    int lo = 1, hi = n;
    while (lo < hi) {
        int m = lo + (hi-lo)/2;
        out << "? " << m << endl;  // endl 换行后立即刷新，裁判这时才能收到询问。
        int r;
        if (!(in >> r) || (r != 0 && r != 1)) return false;
        if (r) hi = m;
        else lo = m+1;
    }
    out << "! " << lo << endl;
    string verdict;
    return (in >> verdict) && verdict == "OK";
}
#ifndef LOCAL_JUDGE
int main() { return play(cin,cout) ? 0 : 1; }
#endif
