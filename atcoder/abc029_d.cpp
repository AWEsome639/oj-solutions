#include <bits/stdc++.h>
using namespace std;
int main(){
    long long N; if(scanf("%lld",&N)!=1) return 0;
    long long ans=0;
    long long p=1;
    while(p<=N){
        long long high=N/(p*10), cur=(N/p)%10, low=N%p;
        if(cur==0) ans+=high*p;
        else if(cur==1) ans+=high*p+low+1;
        else ans+=(high+1)*p;
        if(p>N/10) break;
        p*=10;
    }
    printf("%lld\n",ans);
    return 0;
}
