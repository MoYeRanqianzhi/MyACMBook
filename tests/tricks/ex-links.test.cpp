#define main exampleMain
#include "../../code/tricks/ex-links.cpp"
#undef main
int main() {
    ios::sync_with_stdio(false);
    mt19937 g(239);
    for(int t=0;t<500;t++) {
        int n=2+g()%12; vector<set<int>> s(n); ostringstream data; data<<n<<'\n';
        for(auto& a:s) {
            int m=1+g()%5; while(sz(a)<m) a.insert(1+g()%16);
            data<<sz(a); for(int v:a) data<<' '<<v; data<<'\n';
        }
        vector<vector<bool>> adj(n,vector<bool>(n));
        for(int i=0;i<n;i++) for(int j=0;j<n;j++)
            for(int x:s[i]) if(s[j].count(x)) adj[i][j]=true;
        auto connected=[&](){
            for(int k=0;k<n;k++) for(int i=0;i<n;i++) for(int j=0;j<n;j++)
                if(adj[i][k] && adj[k][j]) adj[i][j]=true;
            return all_of(all(adj[0]),[](bool x){return x;});
        };
        istringstream in(data.str()); ostringstream out;
        auto a=cin.rdbuf(in.rdbuf()); auto b=cout.rdbuf(out.rdbuf());
        exampleMain(); cin.rdbuf(a); cout.rdbuf(b); cin.clear();
        if(!connected()) {assert(out.str()=="impossible\n");continue;}
        adj.assign(n,vector<bool>(n)); istringstream result(out.str());
        for(int i=1;i<n;i++) {
            int p,q,x; assert(result>>p>>q>>x); --p; --q;
            assert(0<=p && p<n && 0<=q && q<n && p!=q && s[p].count(x) && s[q].count(x));
            adj[p][q]=adj[q][p]=true;
        }
        string extra; assert(!(result>>extra) && connected());
    }
}
