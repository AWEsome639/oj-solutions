#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<ll>A(N+1),B(N+1),C(N+1);for(int i=1;i<=N;i++)scanf("%lld",&A[i]);for(int i=1;i<=N;i++)scanf("%lld",&B[i]);for(int i=1;i<=N;i++)scanf("%lld",&C[i]);
 ll best=LLONG_MIN, ans=LLONG_MIN; ll preA=0,preB=0,preC=0; // maintain prefix sums step by step
 // We'll compute prefix arrays first
 vector<ll> pA(N+1,0),pB(N+1,0),pC(N+1,0);for(int i=1;i<=N;i++){pA[i]=pA[i-1]+A[i];pB[i]=pB[i-1]+B[i];pC[i]=pC[i-1]+C[i];}
 best=pA[1]-pB[1];
 for(int y=2;y<=N-1;y++){ // x ranges 1..y-1 -> best already includes x=1..y-1 when updated before use
   ll cand=best + pB[y] + (pC[N]-pC[y]); if(cand>ans)ans=cand;
   ll v=pA[y]-pB[y]; if(v>best)best=v;
 }
 printf("%lld\n",ans);return 0;}
