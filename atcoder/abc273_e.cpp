#include <bits/stdc++.h>
using namespace std;
int main(){
    int Q; if(scanf("%d",&Q)!=1) return 0;
    // node 0 = empty (depth 0, value -1)
    vector<int> val(Q+1,0), par(Q+1,-1), dep(Q+1,0);
    int cnt=0;              // last node index used
    unordered_map<int,int> page;   // page number -> node id (0 = empty sequence)
    page.reserve(1<<20);
    int cur=0;
    string out; out.reserve((size_t)Q*8);
    for(int qi=0;qi<Q;qi++){
        char op[10]; scanf("%s",op);
        if(op[0]=='A'){
            int x; scanf("%d",&x);
            ++cnt; val[cnt]=x; par[cnt]=cur; dep[cnt]=dep[cur]+1; cur=cnt;
        } else if(op[0]=='D'){
            if(cur!=0) cur=par[cur];
        } else if(op[0]=='S'){
            int y; scanf("%d",&y);
            page[y]=cur;
        } else {
            int z; scanf("%d",&z);
            auto it=page.find(z);
            cur = (it==page.end())? 0 : it->second;
        }
        out += to_string(cur==0? -1 : val[cur]);
        out.push_back(' ');
    }
    printf("%s\n",out.c_str());
    return 0;
}
