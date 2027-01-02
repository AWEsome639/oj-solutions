#include <bits/stdc++.h>
using namespace std;
int main(){long long N,M,K; if(scanf("%lld %lld %lld",&N,&M,&K)!=3)return 0;
 __int128 sum=0; for(long long i=0;i<M;i++){long long a; scanf("%lld",&a); sum+=a;}
 __int128 cap=(__int128)N*(__int128)K; puts(sum<=cap?"Yes":"No"); return 0;}
