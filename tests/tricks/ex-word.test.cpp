#define main exampleMain
#include "../../code/tricks/ex-word.cpp"
#undef main
int main() {
    mt19937 g(193);
    for (int t=0;t<450;t++) {
        int n=1+g()%20; ll k=1+g()%40; string s(n,'a');
        for(char& c:s) c+=g()%5;
        if(!t) n=5,k=1000000000000000000LL,s="delft";
        istringstream in(to_string(n)+" "+to_string(k)+" "+s); ostringstream out;
        auto a=cin.rdbuf(in.rdbuf()); auto b=cout.rdbuf(out.rdbuf());
        exampleMain(); cin.rdbuf(a); cout.rdbuf(b); cin.clear();
        for(int j=0;t && j<k;j++) {
            string u=s+s; s.clear();
            for(int i=0;i<2*n;i+=2) s+=u[i];
        }
        assert(out.str()==s+"\n");
    }
}
