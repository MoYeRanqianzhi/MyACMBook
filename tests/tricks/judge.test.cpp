#include "../prelude.h"
#define main judgeMain
#include "../../code/tricks/judge.cpp"
#undef main
int main() {
    mt19937 g(321);
    for(int i=0;i<500;i++) {
        int n=i<2 ? 1 : int(g()%INT_MAX)+1;
        int secret=i%3==0 ? 1 : i%3==1 ? n : int(g()%n)+1;
        Judge j(n,secret); ostream wire(&j);
        assert(play(j.reply,wire) && j.done && j.accepted);
    }
    for(string s:{"? 1 2\n","? 0\n","! 2\n","? 1","?\n1\n","$ 1\n"}) {
        Judge j(2,1); ostream wire(&j); wire<<s<<flush;
        assert(j.done && !j.accepted && j.reply.str()=="-1");
    }
    Judge j(2,1); ostream wire(&j); wire<<"? 1\n"; assert(j.reply.str()=="2");
    wire<<flush; assert(j.reply.str()=="1"); wire<<"? 1"<<endl; assert(j.reply.str()=="-1");
}
