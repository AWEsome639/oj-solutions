#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int par[400005],sz[400005],ec[400005];
int find(int a){while(par[a]!=a){par[a]=par[par[a]];a=par[a];}return a;}
void uni(int a,int b){a=find(a);b=find(b);if(a==b)return;if(sz[a]<sz[b])swap(a,b);par[b]=a;sz[a]+=sz[b];}
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<ll>a(N),b(N);vector<ll>xs;xs.reserve(2*N);
 for(int i=0;i<N;i++){ll x,r;scanf("%lld %lld",&x,&r);a[i]=x+r;b[i]=x-r;xs.push_back(a[i]);xs.push_back(b[i]);}
 sort(xs.begin(),xs.end());xs.erase(unique(xs.begin(),xs.end()),xs.end());int M=xs.size();
 for(int i=0;i<M;i++){par[i]=i;sz[i]=1;}
 for(int i=0;i<N;i++){int u=lower_bound(xs.begin(),xs.end(),a[i])-xs.begin();int v=lower_bound(xs.begin(),xs.end(),b[i])-xs.begin();uni(u,v);}
 for(int i=0;i<N;i++){int u=lower_bound(xs.begin(),xs.end(),a[i])-xs.begin();ec[find(u)]++;}
 long long ans=0;for(int i=0;i<M;i++)if(find(i)==i)ans+=min(ec[i],sz[i]);
 printf("%lld\n",ans);return 0;}
