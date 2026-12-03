#define main exampleMain
#include "../../code/geometry/ex-cookie.cpp"
#undef main
int main() {
    vector<int> d;
    for(int x=1;x<=40;x++) for(int y=1;y<=40;y++) for(int i=0;i<4;i++) d.push_back(x*x+y*y);
    sort(all(d)); mt19937 g(298);
    for(int t=0;t<405;t++) {
        int s=t<5 ? vector<int>{1,3,4,11,59}[t] : 1+g()%1500;
        istringstream in(to_string(s)); ostringstream out;
        auto a=cin.rdbuf(in.rdbuf()); auto b=cout.rdbuf(out.rdbuf());
        exampleMain(); cin.rdbuf(a); cout.rdbuf(b); cin.clear();
        assert(abs(stold(out.str())-sqrtl(d[s]))<1e-8L);
    }
}
