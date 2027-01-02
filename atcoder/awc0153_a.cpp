#include <bits/stdc++.h>
using namespace std;
int main(){int N,K; if(scanf("%d %d",&N,&K)!=2)return 0;
 vector<long long> A(N+1); for(int i=1;i<=N;i++) scanf("%lld",&A[i]);
 vector<int> B(K); for(int j=0;j<K;j++) scanf("%d",&B[j]);
 for(int j=0;j<K;j++){ long long c; scanf("%lld",&c); A[B[j]]=c; }
 long long tot=0; for(int i=1;i<N;i++) tot+=llabs(A[i+1]-A[i]);
 printf("%lld\n",tot); return 0;}
