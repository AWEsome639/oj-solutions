#include <bits/stdc++.h>
using namespace std;
static char g[105][105];
static int vis[105], orderArr[105], ordN;
static int n;
static void dfs1(int u){
    vis[u]=1;
    for(int v=0;v<n;v++) if(g[u][v]=='Y' && !vis[v]) dfs1(v);
    orderArr[ordN++]=u;
}
static void dfs2(int u){
    vis[u]=1;
    for(int v=0;v<n;v++) if(g[v][u]=='Y' && !vis[v]) dfs2(v);
}
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        scanf("%d",&n);
        for(int i=0;i<n;i++) scanf("%s",g[i]);
        memset(vis,0,sizeof(vis));
        ordN=0;
        for(int i=0;i<n;i++) if(!vis[i]) dfs1(i);
        memset(vis,0,sizeof(vis));
        int comps=0;
        for(int i=ordN-1;i>=0;i--){
            int u=orderArr[i];
            if(!vis[u]){ comps++; dfs2(u); }
        }
        printf("%d\n",comps);
    }
    return 0;
}
