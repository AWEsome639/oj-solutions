#include <cstdio>
#include <vector>
#include <algorithm>
#include <queue>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1)return 0;
    vector<vector<int>> g(N+1);
    for(int i=0;i<N-1;i++){
        int u,v; if(scanf("%d %d",&u,&v)!=2) return 0;
        g[u].push_back(v); g[v].push_back(u);
    }
    if(N==1){ printf("NONE\n"); return 0; }
    vector<int> par(N+1,0), ord, sz(N+1,1);
    vector<char> vis(N+1,0);
    queue<int> q; q.push(1); vis[1]=1;
    while(!q.empty()){
        int u=q.front(); q.pop(); ord.push_back(u);
        for(int v:g[u]) if(!vis[v]){ vis[v]=1; par[v]=u; q.push(v); }
    }
    for(int i=(int)ord.size()-1;i>=0;i--){
        int u=ord[i]; sz[u]=1;
        for(int v:g[u]) if(par[v]==u) sz[u]+=sz[v];
    }
    vector<int> ans;
    for(int u=1;u<=N;u++){
        bool ok=true;
        for(int v:g[u]) if(par[v]==u){ if(sz[v]*2>N){ ok=false; break; } }
        if(ok && (N-sz[u])*2>N) ok=false;
        if(ok) ans.push_back(u);
    }
    if(ans.empty()) printf("NONE\n");
    else for(int x:ans) printf("%d\n", x);
    return 0;
}
