#include <bits/stdc++.h>
using namespace std;
struct Row{ string nick, country; int cf, tc; };
static bool cmpOp(int v, const string& op, int x){
    if(op=="<") return v<x;
    if(op==">") return v>x;
    if(op=="<=") return v<=x;
    if(op==">=") return v>=x;
    if(op=="==") return v==x;
    if(op=="!=") return v!=x;
    return false;
}
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int M,N;
    if(!(cin>>M>>N)) return 0;
    vector<Row> rows(M);
    for(int i=0;i<M;i++){
        cin>>rows[i].nick>>rows[i].country>>rows[i].cf>>rows[i].tc;
    }
    string out;
    out.reserve((size_t)N*100 + (size_t)M*N*21);
    for(int qi=1;qi<=N;qi++){
        string c1,op1,c2,op2,logic;
        int v1,v2;
        cin>>c1>>op1>>v1>>logic>>c2>>op2>>v2;
        out += "Query #" + to_string(qi) + ":\n";
        vector<string> hits;
        for(const Row& r: rows){
            int a = (c1=="CF_Rating")? r.cf : r.tc;
            int b = (c2=="CF_Rating")? r.cf : r.tc;
            bool ok1 = cmpOp(a, op1, v1);
            bool ok2 = cmpOp(b, op2, v2);
            bool ok = (logic=="AND")? (ok1 && ok2) : (ok1 || ok2);
            if(ok) hits.push_back(r.nick);
        }
        sort(hits.begin(), hits.end());
        for(auto &h: hits){ out += h; out += '\n'; }
    }
    cout << out;
    return 0;
}
