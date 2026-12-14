#include <bits/stdc++.h>
using namespace std;
const int MAXN = 50005;
const int MAXM = 100005;
int N, M, A, B;
vector<pair<int, int>> adj[MAXN];
int tin[MAXN], low[MAXN], timer = 0;
bool isBridge[MAXM];
int par[MAXN], rnk[MAXN];
int find(int x){ while(par[x]!=x){par[x]=par[par[x]];x=par[x];} return x; }
void unite(int a,int b){ a=find(a);b=find(b); if(a==b)return; if(rnk[a]<rnk[b])swap(a,b); par[b]=a; if(rnk[a]==rnk[b])rnk[a]++; }
void dfs(int u,int pe){
    tin[u]=low[u]=++timer;
    for(auto&e:adj[u]){ int v=e.first,id=e.second; if(id==pe)continue;
        if(tin[v]) low[u]=min(low[u],tin[v]);
        else { dfs(v,id); low[u]=min(low[u],low[v]); if(low[v]>tin[u])isBridge[id]=true; } }
}
vector<int> tree[MAXN];
int comp[MAXN]; bool marked[MAXN]; int parent[MAXN];
void bfsPath(int s,int t){
    queue<int> q; q.push(s); parent[s]=-1;
    while(!q.empty()){ int u=q.front();q.pop();
        for(int v:tree[u]){ if(v==parent[u])continue; parent[v]=u; q.push(v); } }
    int b=find(t);
    while(b!=s && b!=-1){ marked[b]=true; b=parent[b]; }
    marked[s]=true;
}
int main(){
    scanf("%d %d %d %d",&N,&M,&A,&B);
    for(int i=0;i<N;i++)par[i]=i;
    for(int i=0;i<M;i++){ int u,v; scanf("%d %d",&u,&v); adj[u].push_back({v,i}); adj[v].push_back({u,i}); }
    dfs(A,-1);
    for(int u=0;u<N;u++) for(auto&e:adj[u]) if(!isBridge[e.second]) unite(u,e.first);
    for(int u=0;u<N;u++) comp[u]=find(u);
    for(int u=0;u<N;u++) for(auto&e:adj[u]) if(isBridge[e.second]) tree[comp[u]].push_back(comp[e.first]);
    bfsPath(comp[A],comp[B]);
    vector<int> ans;
    for(int u=0;u<N;u++) if(!marked[comp[u]]) ans.push_back(u);
    printf("%d\n",(int)ans.size());
    for(int u:ans) printf("%d\n",u);
    return 0;
}
// Time: O(N + M), Memory: O(N + M)
