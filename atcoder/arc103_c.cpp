#include <bits/stdc++.h>
using namespace std;
int main(){
    static char s[100005];
    if(scanf("%s",s)!=1) return 0;
    int n=(int)strlen(s);
    if(s[n-1]=='1'){ printf("-1\n"); return 0; }
    if(s[0]=='0'){ printf("-1\n"); return 0; }
    for(int i=1;i<=n;i++){
        if((s[i-1]=='1') != (s[n-i-1]=='1')){ printf("-1\n"); return 0; }
    }
    vector<int> P;
    for(int i=1;i<=n;i++) if(s[i-1]=='1' && 2*i<=n) P.push_back(i);
    vector<pair<int,int>> edges;
    int spineNodes=(int)P.size()+1;
    for(int i=1;i<spineNodes;i++) edges.push_back({i,i+1});
    int nextId=spineNodes+1;
    int prev=0;
    for(size_t j=0;j<P.size();j++){
        int v=(int)j+1;
        int leaves=P[j]-prev-1;
        for(int k=0;k<leaves;k++) edges.push_back({v, nextId++});
        prev=P[j];
    }
    int need = n - prev - 1;
    for(int k=0;k<need;k++) edges.push_back({spineNodes, nextId++});
    if(nextId-1!=n){ printf("-1\n"); return 0; }
    for(auto &e : edges) printf("%d %d\n", e.first, e.second);
    return 0;
}
