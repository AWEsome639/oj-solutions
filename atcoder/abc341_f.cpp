#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int N,M;int W[5005];ll A[5005];
vector<int> adj[5005];
ll dp[5005];
int main(){scanf("%d %d",&N,&M);
 for(int i=0;i<M;i++){int u,v;scanf("%d %d",&u,&v);adj[u].push_back(v);adj[v].push_back(u);}
 for(int i=1;i<=N;i++)scanf("%d",&W[i]);
 for(int i=1;i<=N;i++)scanf("%lld",&A[i]);
 vector<int> ord(N);for(int i=0;i<N;i++)ord[i]=i+1;
 sort(ord.begin(),ord.end(),[&](int a,int b){return W[a]<W[b];});
 for(int x:ord){
   // knapsack capacity W[x]-1
   int cap=W[x]-1;
   vector<ll> f(cap+1,0);
   for(int y:adj[x]){if(W[y]>=W[x])continue;
     for(int c=cap;c>=W[y];c--) f[c]=max(f[c],f[c-W[y]]+dp[y]);}
   ll best=0;for(int c=0;c<=cap;c++)best=max(best,f[c]);
   dp[x]=1+best;
 }
 ll ans=0;for(int i=1;i<=N;i++)ans+=A[i]*dp[i];
 printf("%lld\n",ans);return 0;}
