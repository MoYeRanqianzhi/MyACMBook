#include "../prelude.h"
#include "../../code/basic/submasks.cpp"

int main() {
    mt19937 gen(3901);
    for (int i=0;i<500;++i) {
        unsigned m = i ? gen()%512 : 0; vector<unsigned> a,b;
        submasks(m,[&](unsigned s){ a.push_back(s); });
        for (int s=m;s>=0;--s) if ((s&m)==unsigned(s)) b.push_back(s);
        assert(a==b);
    }
    int calls=0; submasks(1u<<31,[&](unsigned){ ++calls; }); assert(calls==2);
}
