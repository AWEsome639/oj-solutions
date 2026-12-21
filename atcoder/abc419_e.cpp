#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF=4000000000000000000LL;
int main(){int N,M,L;if(scanf("%d %d %d",&N,&M,&L)!=3)return 0;vector<int>A(N);for(int i=0;i<N;i++)scanf("%d",&A[i]);
 vector<ll> dp(M,INF), ndp(M); dp[0]=0;
 for(int r=0;r<L;r++){ vector<ll> c(M,0); for(int i=r;i<N;i+=L){ int a=A[i]; for(int b=0;b<M;b++){ int d=b-a; if(d<0)d+=M; c[b]+=d; } }
   fill(ndp.begin(),ndp.end(),INF);
   for(int s=0;s<M;s++){ if(dp[s]>=INF) continue; ll ds=dp[s]; for(int b=0;b<M;b++){ int ns=s+b; if(ns>=M)ns-=M; ll v=ds+c[b]; if(v<ndp[ns])ndp[ns]=v; } }
   dp.swap(ndp);
 }
 printf("%lld\n",dp[0]); return 0;}
