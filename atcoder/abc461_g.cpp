#include <bits/stdc++.h>
using namespace std;
int N,M;
vector<vector<int>> adj;
vector<int> pairU,pairV,dist_;
bool bfs(){queue<int> q;bool found=false;for(int u=1;u<=N;u++){if(pairU[u]==0){dist_[u]=0;q.push(u);}else dist_[u]=-1;}
 while(!q.empty()){int u=q.front();q.pop();for(int v:adj[u]){int u2=pairV[v];if(u2==0)found=true;else if(dist_[u2]<0){dist_[u2]=dist_[u]+1;q.push(u2);}}}return found;}
bool dfs(int u){for(int v:adj[u]){int u2=pairV[v];if(u2==0||(dist_[u2]==dist_[u]+1&&dfs(u2))){pairU[u]=v;pairV[v]=u;return true;}}dist_[u]=-1;return false;}
int main(){scanf("%d %d",&N,&M);adj.assign(N+1,{});for(int i=0;i<M;i++){int u,v;scanf("%d %d",&u,&v);adj[u].push_back(v);adj[v].push_back(u);}
 pairU.assign(N+1,0);pairV.assign(N+1,0);dist_.assign(N+1,0);
 int mm=0;
 while(bfs()){for(int u=1;u<=N;u++)if(pairU[u]==0&&dfs(u))mm++;}
 long long ans=2026LL*N-1013LL*mm;
 printf("%lld\n",ans);return 0;}
