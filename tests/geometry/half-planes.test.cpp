#include "../prelude.h"
#include "../../code/geometry/lines.cpp"
#include "../../code/geometry/half-planes.cpp"
int main() {
    mt19937 g(823);
    vector<D> box{{-6,-6},{6,-6},{6,6},{-6,6}};
    for(int t=0;t<500;t++) {
        vector<pair<D,D>> lines;
        for(int i=0;i<8;i++) {
            D a(int(g()%13)-6,int(g()%13)-6), b(int(g()%13)-6,int(g()%13)-6);
            if(a!=b) lines.emplace_back(a,b);
        }
        auto p=halfPlanes(box,lines);
        for(int i=0;i<4;i++) lines.emplace_back(box[i],box[(i+1)%4]);
        auto ok=[&](D q){for(auto [a,b]:lines) if(det(b-a,q-a)<-1e-9) return false; return true;};
        vector<D> verts;
        for(auto [a,b]:lines) for(auto [c,d]:lines) {
            auto q=lineHit(a,b-a,c,d-c);
            if(q && ok(*q) && none_of(all(verts),[&](D z){return abs(z-*q)<1e-8;})) verts.push_back(*q);
        }
        if(verts.size()<3) {assert(p.empty());continue;}
        for(D q:verts) assert(any_of(all(p),[&](D z){return abs(z-q)<1e-8;}));
        for(D q:p) assert(ok(q));
    }
}
