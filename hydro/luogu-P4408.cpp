#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;vector<vector<pair<int,ll>>> adj(N+1);for(int i=0;i<M;i++){int u,v;ll w;scanf("%d %d %lld",&u,&v,&w);adj[u].push_back(make_pair(v,w));adj[v].push_back(make_pair(u,w));}
 vector<ll> d(N+1,-1);
 auto bfs=[&](int s,vector<ll>&out){out.assign(N+1,-1);out[s]=0;vector<int> q;q.reserve(N);q.push_back(s);for(size_t h=0;h<q.size();h++){int u=q[h];for(size_t k=0;k<adj[u].size();k++){int v=adj[u][k].first;ll w=adj[u][k].second;if(out[v]<0){out[v]=out[u]+w;q.push_back(v);}}}
   int best=s;for(int i=1;i<=N;i++)if(out[i]>out[best])best=i;return best;};
 vector<ll> d0;int X=bfs(1,d0);
 vector<ll> dX;int Y=bfs(X,dX);
 vector<ll> dY;bfs(Y,dY);
 ll diam=dX[Y];ll extra=0;for(int i=1;i<=N;i++){ll m=min(dX[i],dY[i]);if(m>extra)extra=m;}
 printf("%lld\n",diam+extra);return 0;}
