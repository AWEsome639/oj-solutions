#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF=(ll)4e18;
struct E{int to;ll w;};
int main(){int T;if(scanf("%d",&T)!=1)return 0;string out;
 while(T--){int n,m,k;scanf("%d %d %d",&n,&m,&k);
  vector<vector<E>> adj(n+1);
  for(int i=0;i<m;i++){int x,y;ll z;scanf("%d %d %lld",&x,&y,&z);adj[x].push_back(E{y,z});}
  vector<int> sp(k);for(int i=0;i<k;i++)scanf("%d",&sp[i]);
  int bits=1;while((1<<bits)<k)bits++;
  ll ans=INF;
  for(int b=0;b<bits;b++){
    for(int dir=0;dir<2;dir++){
      vector<ll> dist(n+1,INF);
      priority_queue<pair<ll,int>,vector<pair<ll,int>>,greater<pair<ll,int>>> pq;
      for(int i=0;i<k;i++){if(((i>>b)&1)==dir){int s=sp[i];if(dist[s]>0){dist[s]=0;pq.push(make_pair(0LL,s));}}}
      while(!pq.empty()){pair<ll,int> pr=pq.top();pq.pop();ll d=pr.first;int u=pr.second;if(d!=dist[u])continue;
        for(size_t e=0;e<adj[u].size();e++){int v=adj[u][e].to;ll nd=d+adj[u][e].w;if(nd<dist[v]){dist[v]=nd;pq.push(make_pair(nd,v));}}}
      for(int i=0;i<k;i++){if(((i>>b)&1)!=dir){ll d=dist[sp[i]];if(d<ans)ans=d;}}
    }
  }
  out+=to_string(ans);out+='\n';
 }
 fputs(out.c_str(),stdout);return 0;}
