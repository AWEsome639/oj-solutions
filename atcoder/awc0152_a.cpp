#include <bits/stdc++.h>
using namespace std;
int main(){long long N,M,S,T; if(scanf("%lld %lld %lld %lld",&N,&M,&S,&T)!=4)return 0;
 long long lo=min(S,T), hi=max(S,T), ans=0;
 for(long long i=0;i<M;i++){long long p,v; scanf("%lld %lld",&p,&v); if(p>=lo&&p<=hi) ans+=v;}
 printf("%lld\n",ans); return 0;}
