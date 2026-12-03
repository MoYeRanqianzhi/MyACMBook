#include "../prelude.h"
#include "../../code/comb-linalg/sequences.cpp"
#include "../../code/comb-linalg/mat.cpp"
#include "../../code/number-theory/pollard.cpp"

using Rows = vector<vector<string>>;

// 对照实际排版用的单元格，而不是在测试里再维护一本相同的数字表。
void tableEquals(const string& text, string header, const Rows& want) {
    size_t pos = text.find(header);
    assert(pos != string::npos);
    istringstream in(text.substr(text.find('\n',pos) + 1));
    string line;
    for (const auto& row : want) {
        assert(getline(in,line));
        string expected = "  ";
        for (const string& cell : row) expected += "[" + cell + "], ";
        expected.pop_back();
        assert(line == expected);
    }
    assert(getline(in,line) && line == ")");
}
int main() {
    filesystem::path dir = filesystem::current_path();
    const string file = "book/chapters/18-appendix.typ";
    while (!filesystem::exists(dir/file)) {
        assert(dir != dir.root_path());
        dir = dir.parent_path();
    }
    ifstream in(dir/file);
    string book((istreambuf_iterator<char>(in)), {});

    Rows ascii;
    for (int i=32; i<127; i+=8) {
        vector<string> row{to_string(i)};
        for (int j=i; j<i+8; j++) {
            ostringstream q; q << quoted(string(1,char(j)));
            row.push_back(j==32 ? "空格" : j==127 ? "—" : "#raw(" + q.str() + ")");
        }
        ascii.push_back(row);
    }
    tableEquals(book,"[起始码]",ascii);
    for (auto [c,s] : vector<pair<char,string>>{
             {'\0',"\\0"},{'\t',"\\t"},{'\n',"\\n"},{'\r',"\\r"},{' '," "}}) {
        assert(book.find("[" + to_string(int(c)) + "], [`'" + s + "'`]") != string::npos);
    }

    Rows primes;
    u64 hi=0;
    for (auto [base,label] : vector<pair<u64,string>>{
             {1000000,"$10^6$"},{1000000000,"$10^9$"},{1ULL<<31,"$2^31$"},
             {1ULL<<61,"$2^61$"},{1000000000000000000ULL,"$10^18$"}}) {
        u64 lo=base-1; hi=base+1;
        while (!isPrime(lo)) --lo;
        while (!isPrime(hi)) ++hi;
        primes.push_back({label,to_string(lo),to_string(hi)});
    }
    tableEquals(book,"[较小的质数]",primes);
    do { ++hi; } while (!isPrime(hi));
    assert(book.find("下一个质数是 " + to_string(hi)) != string::npos);

    Rows ntt(2);
    int i=0;
    for (auto [odd,k] : vector<pii>{{5,25},{7,26},{119,23},{479,21}}) {
        u64 p=(u64(odd)<<k)+1;
        assert(isPrime(p));
        auto factors=factorize(p-1);
        u64 g=2;
        while (any_of(all(factors), [&](u64 q){return powMod(g,(p-1)/q,p)==1;})) ++g;
        ntt[i/2].push_back(to_string(p));
        ntt[i++/2].push_back(to_string(g));
    }
    tableEquals(book,"[模数], [原根]",ntt);

    Counts c(10,MOD); Mat fib(2);
    fib.a={{1,1},{1,0}};
    Rows counts, triangles;
    for (int n=0; n<=10; n++) {
        // 每个排列有唯一的环数，第一类斯特林数的行和即 n!。
        ll fact=accumulate(all(c.cycle[n]),0LL);
        counts.push_back({to_string(n),to_string(c.cat[n]),to_string(c.bell[n]),
            to_string(c.part[n]),to_string(mpow(fib,n).a[0][1]),to_string(c.der[n]),
            to_string(fact),to_string(to_string(fact).size())});
        if (n<=6) {
            auto triangle=[&](const vector<ll>& row){
                string s;
                for (int j=0; j<=n; j++) s+=(j ? ", " : "")+to_string(row[j]);
                return s;
            };
            triangles.push_back({to_string(n),triangle(c.cycle[n]),triangle(c.group[n])});
        }
    }
    tableEquals(book,"[阶乘位数]",counts);
    tableEquals(book,"[第一类：按环数]",triangles);
    for (int bits : {32,64}) {
        int n=0; ll f=1, limit=bits==32 ? INT32_MAX : INT64_MAX;
        while (f<=limit/(n+1)) { ++n; f*=n; }
        string bound=to_string(bits)+" 位最大能存 $"+to_string(n)+"! = "+to_string(f)+"$";
        assert(book.find(bound)!=string::npos);
    }
    // 术语表要按英文字母顺序排列：纸上查词全靠这个顺序，所以顺序和拼写都要检查。
    string marker="header: ([英文], [题面中的含义]),";
    size_t at=book.find(marker); assert(at!=string::npos);
    istringstream glossary(book.substr(at+marker.size()+1));
    string previous, line; int words=0;
    while (getline(glossary,line) && line!=")") {
        assert(line.starts_with("  ["));
        string key=line.substr(3,line.find("], [")-3);
        assert(previous<key); previous=key; ++words;
    }
    assert(words>=140 && words<=170);
}
