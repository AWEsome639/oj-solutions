#include <bits/stdc++.h>
using namespace std;
int main(){int N,M; if(scanf("%d %d",&N,&M)!=2)return 0;
 vector<long long> A(N+1); for(int i=1;i<=N;i++) scanf("%lld",&A[i]);
 for(int j=0;j<M;j++){int b; long long c; scanf("%d %lld",&b,&c); if(A[b]>=c) A[b]-=c;}
 for(int i=1;i<=N;i++) printf("%lld%c",A[i], i==N?'\n':' ');
 return 0;}
