#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    for(int tc=1;tc<=T;tc++){
        int S; scanf("%d",&S);
        unordered_map<string,string> nxt;
        unordered_map<string,int> indeg;
        vector<string> names;
        for(int i=0;i<S-1;i++){
            char a[256],b[256];
            scanf("%s %s",a,b);
            nxt[a]=b;
            indeg[a]+=0;
            indeg[b]++;
            names.push_back(a); names.push_back(b);
        }
        string start;
        for(auto &kv: indeg) if(kv.second==0){ start=kv.first; break; }
        printf("Scenario #%d:\n",tc);
        string cur=start;
        for(int i=0;i<S;i++){
            printf("%s\n",cur.c_str());
            auto it=nxt.find(cur);
            if(it!=nxt.end()) cur=it->second;
        }
        printf("\n");
    }
    return 0;
}
