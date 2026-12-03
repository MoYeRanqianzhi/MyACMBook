#include <cassert>
#define main exampleMain
#include "../../code/geometry/ex-sea.cpp"
#undef main
int main() {
    mt19937 g(199);
    for(int t=0;t<500;t++) {
        int n=g()%18+3; vector<int> x(n),y(n);
        for(int i=1;i<n;i++) {x[i]=x[i-1]+1+g()%5;if(i+1<n)y[i]=1+g()%20;}
        ostringstream data; data<<n<<'\n';
        for(int i=0;i<n;i++) data<<x[i]<<' '<<y[i]<<'\n';
        long double best=0;
        for(int i=1;i+1<n;i++) for(int dir:{-1,1}) {
            long double angle=90;
            for(int j=i+dir;j>=0&&j<n;j+=dir) angle=min(angle,atan2l(y[i]-y[j],abs(x[i]-x[j])));
            best=max(best,angle);
        }
        istringstream in(data.str()); ostringstream out;
        auto a=cin.rdbuf(in.rdbuf()); auto b=cout.rdbuf(out.rdbuf());
        exampleMain(); cin.rdbuf(a); cout.rdbuf(b); cin.clear();
        assert(abs(stold(out.str())-best*180/acosl(-1))<1e-8L);
    }
}
