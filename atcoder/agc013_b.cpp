#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M;
    if(scanf("%d %d",&N,&M)!=2) return 0;
    vector<vector<int>> adj(N);
    for(int i=0;i<M;i++){ int a,b; scanf("%d %d",&a,&b); --a;--b; adj[a].push_back(b); adj[b].push_back(a); }
    vector<char> vis(N,0);
    vis[0]=1;
    deque<int> path; path.push_back(0);
    // extend forward from back
    while(true){
        int v=path.back();
        int nxt=-1;
        for(int u : adj[v]) if(!vis[u]){ nxt=u; break; }
        if(nxt<0) break;
        vis[nxt]=1; path.push_back(nxt);
    }
    // extend backward from front
    while(true){
        int v=path.front();
        int nxt=-1;
        for(int u : adj[v]) if(!vis[u]){ nxt=u; break; }
        if(nxt<0) break;
        vis[nxt]=1; path.push_front(nxt);
    }
    printf("%d\n",(int)path.size());
    for(size_t i=0;i<path.size();i++) printf("%d%c", path[i]+1, i+1==path.size()?'\n':' ');
    return 0;
}
