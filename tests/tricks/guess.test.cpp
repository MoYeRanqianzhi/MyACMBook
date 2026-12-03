#include "../prelude.h"
#define main clientMain
#include "../../code/tricks/guess.cpp"
#undef main
int main() {
    for(string input:{"", "4", "4 -1", "4 nope", "1 WA", "1"}) {
        istringstream in(input); ostringstream out; assert(!play(in,out));
    }
    istringstream in("4 0 1 OK"); ostringstream out;
    assert(play(in,out) && out.str()=="? 2\n? 3\n! 3\n");
}
