#include "../prelude.h"
#include "../../code/dp/pack.cpp"

int main() {
    mt19937 rng(451);
    for (int z=0;z<230;++z) {
        int c=rng()%18; Pack p(c); vector<ll> best(c+1);
        for (int t=0;t<7;++t) {
            int w=1+rng()%7,v=int(rng()%14)-4,how=rng()%4,lim=rng()%8;
            vector<pair<int,ll>> choices;
            if (how==3) {
                vector<pair<int,ll>> group(rng()%5);
                for (auto& [a,b]:group) { a=1+rng()%7; b=int(rng()%12)-3; }
                p.group(group); choices=group;
            } else {
                if (how==0) { p.once(w,v); lim=1; }
                if (how==1) { p.unlimited(w,v); lim=c/w; }
                if (how==2) p.split(w,v,lim);
                for (int a=1;a<=lim;++a) choices.emplace_back(a*w,a*v);
            }
            auto next=best;
            for (int j=0;j<=c;++j) for (auto [a,b]:choices)
                if (a<=j) next[j]=max(next[j],best[j-a]+b);
            best=next; assert(p.f==best);
        }
    }
    Pack p(10); p.split(1,5,INT_MAX); assert(p.f[10]==50);
}
