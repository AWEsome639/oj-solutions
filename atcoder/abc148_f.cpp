#include <bits/stdc++.h>
using namespace std;
int N,u,v;
vector<vector<int>> adj;
vector<int> bfs(int s){
    vector<int> d(N,-1); d[s]=0; vector<int> q; q.push_back(s);
    for(size_t i=0;i<q.size();i++){ int x=q[i]; for(int y:adj[x]) if(d[y]<0){ d[y]=d[x]+1; q.push_back(y);} }
    return d;
}
int main(){
    scanf("%d %d %d",&N,&u,&v); u--;v--;
    adj.assign(N,{});
    for(int i=0;i<N-1;i++){int a,b;scanf("%d %d",&a,&b); a--;b--; adj[a].push_back(b); adj[b].push_back(a);}
    auto dt=bfs(u), da=bfs(v);
    int ans=0;
    for(int i=0;i<N;i++) if(dt[i]<da[i]) ans=max(ans, da[i]-1);
    printf("%d\n",ans);
    return 0;
}
