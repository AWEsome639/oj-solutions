
#include <bits/stdc++.h>
using namespace std;
int main(){long long N,M,B;if(scanf("%lld %lld %lld",&N,&M,&B)!=3)return 0;
long long sa=0,sc=0;for(int i=0;i<N;i++){long long x;scanf("%lld",&x);sa+=x;}
for(int i=0;i<M;i++){long long x;scanf("%lld",&x);sc+=x;}
long long ans=M*sa+N*sc+N*M*B;printf("%lld\n",ans);return 0;}
