#include "../prelude.h"
#include "../../code/basic/search.cpp"

int main() {
    mt19937 g(73);
    for (int i=0;i<500;++i) {
        double x=(int(g()%20000)-10000)/8.0;
        double r=firstReal(-1500,1500,[&](double v){return v>=x;});
        assert(r>=x && r-x<1e-10);
    }
    assert(firstReal(-1,0,[](double x){return x>=0;})==0);
}
