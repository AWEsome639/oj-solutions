#include <bits/stdc++.h>
using namespace std;
int main(){int N,Q; long long K; if(scanf("%d %lld %d",&N,&K,&Q)!=3)return 0;
 vector<long long> C(N+2); for(int i=1;i<=N;i++) scanf("%lld",&C[i]);
 vector<long long> d(N+3,0);
 for(int j=0;j<Q;j++){int l,r; scanf("%d %d",&l,&r); d[l]++; d[r+1]--;}
 long long cur=0;
 for(int i=1;i<=N;i++){cur+=d[i]; C[i]+=cur*K;}
 for(int i=1;i<=N;i++) printf("%lld%c",C[i], i==N?'\n':' ');
 return 0;}
