#include <bits/stdc++.h>
using namespace std;

int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2) return 0;
    vector<vector<int>> g(n+1);
    vector<int> deg(n+1,0);
    for(int i=0;i<m;i++){
        int u,v;
        if(scanf("%d %d",&u,&v)!=2) return 0;
        g[u].push_back(v);
        g[v].push_back(u);
        deg[u]++; deg[v]++;
    }
    // an isolated town can never be covered by the other guild
    for(int i=1;i<=n;i++){
        if(deg[i]==0){ printf("NIE\n"); return 0; }
    }
    // bipartite coloring on each spanning tree: K / S alternating
    vector<int> color(n+1,0); // 1=K, 2=S
    for(int s=1;s<=n;s++){
        if(color[s]) continue;
        color[s]=1;
        queue<int> q; q.push(s);
        while(!q.empty()){
            int u=q.front(); q.pop();
            for(int v:g[u]){
                if(color[v]==0){
                    color[v]=3-color[u];
                    q.push(v);
                }
            }
        }
    }
    printf("TAK\n");
    for(int i=1;i<=n;i++){
        printf("%c\n", color[i]==1?'K':'S');
    }
    return 0;
}
