#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int par[100005];ll mx[100005];bool act[100005];ll t[100005];
int find(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
int main(){int n;if(scanf("%d",&n)!=1)return 0;for(int i=1;i<=n;i++)scanf("%lld",&t[i]);vector<vector<int>> adj(n+1);for(int i=0;i<n-1;i++){int u,v;scanf("%d %d",&u,&v);adj[u].push_back(v);adj[v].push_back(u);}
 for(int i=1;i<=n;i++){par[i]=i;mx[i]=t[i];act[i]=false;}
 vector<int> ord(n);for(int i=0;i<n;i++)ord[i]=i+1;sort(ord.begin(),ord.end(),[&](int a,int b){return t[a]<t[b];});
 ll ans=0;
 for(int oi=0;oi<n;oi++){int v=ord[oi];act[v]=true;
   for(size_t k=0;k<adj[v].size();k++){int u=adj[v][k];if(!act[u])continue;int a=find(v),b=find(u);if(a==b)continue;
     ans+=t[v]+mx[b];
     par[a]=b; if(mx[b]<t[v])mx[b]=t[v];
   }
 }
 printf("%lld\n",ans);return 0;}
