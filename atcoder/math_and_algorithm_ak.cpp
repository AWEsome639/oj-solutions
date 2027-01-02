
#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<long long> pre(N+1,0);
for(int i=1;i<=N-1;i++){long long a;scanf("%lld",&a);pre[i+1]=pre[i]+a;}
int M;scanf("%d",&M);vector<int>B(M);for(int i=0;i<M;i++)scanf("%d",&B[i]);
long long ans=0;for(int i=0;i+1<M;i++){int u=B[i],v=B[i+1];if(u>v)swap(u,v);ans+=pre[v]-pre[u];}
printf("%lld\n",ans);return 0;}
