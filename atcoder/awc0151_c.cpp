#include <bits/stdc++.h>
using namespace std;
int main(){int N,Q; if(scanf("%d %d",&N,&Q)!=2)return 0;
 vector<long long> A(N),T(N); for(int i=0;i<N;i++) scanf("%lld %lld",&A[i],&T[i]);
 vector<long long> d(N+2,0);
 for(int j=0;j<Q;j++){int l,r; long long x; scanf("%d %d %lld",&l,&r,&x); d[l]+=x; d[r+1]-=x;}
 long long cur=0,cnt=0;
 for(int i=1;i<=N;i++){cur+=d[i]; if(A[i-1]+cur>=T[i-1]) cnt++;}
 printf("%lld\n",cnt); return 0;}
