#include <cstdio>
#include <vector>
#include <queue>
int main(){int N,X,Y;scanf("%d %d %d",&N,&X,&Y);std::vector<std::vector<int>> adj(N+1);for(int i=1;i<N;i++){adj[i].push_back(i+1);adj[i+1].push_back(i);}adj[X].push_back(Y);adj[Y].push_back(X);static long long ans[2005];for(int s=1;s<=N;s++){std::vector<int> d(N+1,-1);std::queue<int> q;d[s]=0;q.push(s);while(!q.empty()){int u=q.front();q.pop();for(size_t k=0;k<adj[u].size();k++){int v=adj[u][k];if(d[v]<0){d[v]=d[u]+1;q.push(v);}}}for(int t=s+1;t<=N;t++)ans[d[t]]++;}for(int k=1;k<=N-1;k++)printf("%lld\n",ans[k]);return 0;}
