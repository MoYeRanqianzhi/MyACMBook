#include "../prelude.h"
#include "../../code/string/subsequence-index.cpp"

int main() {
    mt19937 rng(13151); array<unsigned char,5> alphabet{0,97,98,128,255};
    for (int rep=0;rep<900;++rep) {
        string s(rng()%28,'b'); for (char& c:s) c=char(alphabet[rng()%5]);
        SubseqIndex t(s);
        for (int j=0;j<20;++j) {
            string q(rng()%11,'b'); for(char& c:q) c=char(alphabet[rng()%5]);
            int k=0;for (char c:s) if(k<sz(q) && q[k]==c) ++k;
            assert(t.has(q)==(k==sz(q)));
        }
    }
}
