#include <cstdio>
#include <vector>
#include <queue>
#include <cstring>
using namespace std;
int n,m,p;
vector<vector<int>> adj;
vector<int> matchL, matchR, distL;
bool bfs(){
    queue<int> q;
    for(int u=0;u<n;u++){ if(matchL[u]==-1){ distL[u]=0; q.push(u);} else distL[u]=-1; }
    bool found=false;
    while(!q.empty()){
        int u=q.front(); q.pop();
        for(int v: adj[u]){
            int w=matchR[v];
            if(w==-1) found=true;
            else if(distL[w]==-1){ distL[w]=distL[u]+1; q.push(w); }
        }
    }
    return found;
}
bool dfs(int u){
    for(int v: adj[u]){
        int w=matchR[v];
        if(w==-1 || (distL[w]==distL[u]+1 && dfs(w))){
            matchL[u]=v; matchR[v]=u; return true;
        }
    }
    distL[u]=-1; return false;
}
int main(){
    if(scanf("%d %d %d",&n,&m,&p)!=3) return 0;
    adj.assign(n,{});
    for(int i=0;i<p;i++){ int a,b; scanf("%d %d",&a,&b); adj[a-1].push_back(b-1); }
    matchL.assign(n,-1); matchR.assign(m,-1); distL.assign(n,-1);
    int res=0;
    while(bfs()){
        for(int u=0;u<n;u++) if(matchL[u]==-1 && dfs(u)) res++;
    }
    printf("%d\n",res);
    return 0;
}
