#include <bits/stdc++.h>
using namespace std;
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    vector<int> deg(N,0);
    vector<vector<int>> adj(N);
    for(int i=0;i<N-1;i++){
        int u,v; scanf("%d %d",&u,&v); u--; v--;
        adj[u].push_back(v); adj[v].push_back(u);
        deg[u]++; deg[v]++;
    }
    long long best=0;
    for(int v=0;v<N;v++){
        vector<int> c;
        c.reserve(adj[v].size());
        for(int u: adj[v]) c.push_back(deg[u]-1);
        sort(c.begin(), c.end(), greater<int>());
        for(int i=0;i<(int)c.size();i++){
            if(c[i]<1) break;
            long long kept = 1LL + (long long)(i+1)*(long long)(1+c[i]);
            if(kept>best) best=kept;
        }
    }
    printf("%lld\n",(long long)N-best);
    return 0;
}
