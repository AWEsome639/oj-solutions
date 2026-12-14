#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=31525197391593473LL;
ll mulmod(ll a,ll b){ return (ll)((__int128)a*b%MOD); }
ll pw(ll a,ll e){ll r=1;while(e){if(e&1)r=mulmod(r,a);a=mulmod(a,a);e>>=1;}return r;}
int main(){
  int n,m,k0; cin>>n>>m>>k0;
  vector<vector<pair<int,ll>>> g(n+1);
  for(int i=0;i<m;i++){int u,v;ll c;cin>>u>>v>>c;g[u].push_back({v,c});g[v].push_back({u,c});}
  int z; cin>>z;
  vector<ll> dist(n+1,LLONG_MAX);
  vector<int> src(n+1,-1);
  priority_queue<pair<ll,int>,vector<pair<ll,int>>,greater<>> pq;
  for(int i=0;i<z;i++){int x;cin>>x;dist[x]=0;src[x]=x;pq.push({0,x});}
  while(!pq.empty()){
    auto [du,u]=pq.top();pq.pop();
    if(du!=dist[u]) continue;
    for(auto [v,w]:g[u]){
      if(dist[v]>du+w){dist[v]=du+w;src[v]=src[u];pq.push({dist[v],v});}
    }
  }
  ll ans=LLONG_MAX;
  for(int u=1;u<=n;u++) for(auto [v,w]:g[u]){
    if(src[u]!=src[v]) ans=min(ans,dist[u]+w+dist[v]);
  }
  ll score=mulmod(k0,pw(ans+1,MOD-2));
  cout<<score<<"\n";
}
// Time: O((n+m) log n), Memory: O(n+m)
