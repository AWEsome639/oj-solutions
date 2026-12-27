#include <bits/stdc++.h>
using namespace std;

// ANALYS_T: single toy program read until EOF (lines may be in any order by level).
// Execute sentences by increasing level; count executed sentences incl. final END.
// Infinite (state repeat or too many steps) -> -1.

static inline unsigned long long mix(unsigned long long x){
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

struct Stmt {
    int type; // 0 ADD, 1 PRINT, 2 GO, 3 IF, 4 END
    int var;
    int val;
    int go;
};

int main(){
    string line;
    vector<string> raw;
    while(getline(cin,line)){
        size_t a=line.find_first_not_of(" \t\r\n");
        if(a==string::npos) continue;
        size_t b=line.find_last_not_of(" \t\r\n");
        raw.push_back(line.substr(a,b-a+1));
    }
    if(raw.empty()) return 0;
    map<int,Stmt> st;
    vector<int> levels;
    for(const string& s : raw){
        size_t sp=s.find(' ');
        int lvl=stoi(s.substr(0,sp));
        string rest=s.substr(sp+1);
        size_t rs=rest.find_first_not_of(" \t");
        if(rs!=string::npos) rest=rest.substr(rs);
        Stmt x;
        x.type=-1; x.var=-1; x.val=0; x.go=-1;
        if(rest=="END"){
            x.type=4;
        } else if(rest.size()>=3 && rest[1]=='+'){
            x.type=0; x.var=rest[0]-'A'; x.val=stoi(rest.substr(2));
        } else if(rest.size()==2 && rest[1]=='?'){
            x.type=1; x.var=rest[0]-'A';
        } else if(rest.size()>=2 && rest[0]=='G' && rest[1]=='O'){
            x.type=2; x.go=stoi(rest.substr(2));
        } else {
            // IF A=5 GO 60
            x.type=3;
            x.var=rest[3]-'A';
            size_t eq=rest.find('=');
            size_t gf=rest.find("GO");
            x.val=stoi(rest.substr(eq+1, gf-eq-1));
            x.go=stoi(rest.substr(gf+2));
        }
        st[lvl]=x;
        levels.push_back(lvl);
    }
    sort(levels.begin(), levels.end());
    int L = levels.size();
    vector<Stmt> code(L);
    for(int i=0;i<L;i++) code[i]=st[levels[i]];

    int vars[26]={0};
    int idx=0;
    long long steps=0;
    const long long LIMIT = 10000000LL;
    unordered_set<unsigned long long> seen;
    seen.reserve(1<<16);
    bool infinite=false;
    while(true){
        unsigned long long h = mix((unsigned long long)levels[idx]);
        for(int i=0;i<26;i++) h = mix(h ^ ((unsigned long long)(unsigned int)vars[i] * 1000003ULL + (unsigned long long)i));
        if(seen.find(h)!=seen.end()){ infinite=true; break; }
        if(steps > LIMIT){ infinite=true; break; }
        seen.insert(h);
        ++steps;
        Stmt &x = code[idx];
        if(x.type==4) break;
        if(x.type==0){
            vars[x.var] += x.val;
            ++idx;
        } else if(x.type==1){
            ++idx;
        } else if(x.type==2){
            idx = int(lower_bound(levels.begin(), levels.end(), x.go) - levels.begin());
        } else {
            if(vars[x.var]==x.val) idx = int(lower_bound(levels.begin(), levels.end(), x.go) - levels.begin());
            else ++idx;
        }
        if(idx>=L){ break; }
    }
    if(infinite) cout << -1 << '\n';
    else cout << steps << '\n';
    return 0;
}
