#include <bits/stdc++.h>
using namespace std;
int main(){int N,M; long long K; if(scanf("%d %d %lld",&N,&M,&K)!=3)return 0;
 vector<long long> A(N+1); for(int i=1;i<=N;i++) scanf("%lld",&A[i]);
 vector<long long> d(N+2,0);
 for(int j=0;j<M;j++){int l,r; scanf("%d %d",&l,&r); d[l]++; d[r+1]--;}
 long long cur=0,cnt=0;
 for(int i=1;i<=N;i++){cur+=d[i]; if(A[i]+cur>=K) cnt++;}
 printf("%lld\n",cnt); return 0;}
