#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){ int N,M; if(!(cin>>N)) return 0; cin>>M;
  const ll INF=LLONG_MAX/4;
  vector<vector<ll>> w(N, vector<ll>(N, INF));
  vector<pair<int,ll>> nb;
  for(int i=0;i<M;i++){ int u,v; ll l; cin>>u>>v>>l; --u; --v;
    if(w[u][v]>l){ w[u][v]=w[v][u]=l; }
    if(u==0) nb.push_back({v,l}); else if(v==0) nb.push_back({u,l});
  }
  int deg=(int)nb.size();
  ll ans=INF;
  for(int a=0;a<deg;a++){
    int src=nb[a].first;
    vector<ll> d(N, INF); vector<char> used(N,0);
    d[src]=0;
    for(int it=0;it<N;it++){
      int u=-1; ll bd=INF;
      for(int v=1;v<N;v++) if(!used[v] && d[v]<bd){ bd=d[v]; u=v; }
      if(u<0) break;
      used[u]=1;
      for(int v=1;v<N;v++) if(!used[v] && w[u][v]<INF && d[u]+w[u][v]<d[v]) d[v]=d[u]+w[u][v];
    }
    for(int b=0;b<deg;b++){ if(b==a) continue; int v=nb[b].first; if(d[v]>=INF) continue;
      ll tot=nb[a].second+nb[b].second+d[v]; if(tot<ans) ans=tot; }
  }
  cout<<(ans>=INF? -1 : ans)<<endl;
  return 0; }
