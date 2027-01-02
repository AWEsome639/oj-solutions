#include <bits/stdc++.h>
using namespace std;
int main(){
    long long N; int M;
    if(scanf("%lld %d",&N,&M)!=2) return 0;
    long long S,T; if(scanf("%lld %lld",&S,&T)!=2) return 0;
    long long lo=min(S,T), hi=max(S,T), sum=0;
    for(int i=0;i<M;i++){ long long p,v; scanf("%lld %lld",&p,&v); if(p>=lo&&p<=hi) sum+=v; }
    printf("%lld\n",sum);
    return 0;
}
