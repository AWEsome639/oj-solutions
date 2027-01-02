#include <bits/stdc++.h>
using namespace std;
int par[200005], sz[200005];
int find(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,M,K; if(!(cin>>N>>M>>K)) return 0;
 vector<int> S(K);
 for(int i=0;i<K;i++) cin>>S[i];
 for(int i=1;i<=N;i++){ par[i]=i; sz[i]=1; }
 for(int i=0;i<M;i++){ int u,v; cin>>u>>v; int a=find(u), b=find(v);
   if(a!=b){ if(sz[a]<sz[b]) swap(a,b); par[b]=a; sz[a]+=sz[b]; } }
 vector<char> seen(N+1,0);
 long long ans=0;
 for(int i=0;i<K;i++){ int r=find(S[i]); if(!seen[r]){ seen[r]=1; ans+=sz[r]; } }
 cout<<ans<<"\n"; return 0;}
