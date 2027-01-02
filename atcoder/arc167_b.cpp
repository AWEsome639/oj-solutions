#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef __int128 ll128;
int main(){
    long long A; long long B; 
    if(scanf("%lld %lld",&A,&B)!=2) return 0;
    const ull M=998244353ULL, T=2*M;
    ull d=1%T;
    long long x=A;
    for(long long p=2;p*p<=x;p++){
        if(x%p) continue;
        int a=0;
        while(x%p==0){x/=p;a++;}
        ll128 t=(ll128)a*B%T;
        t=(t+1)%T;
        d=(ull)((ll128)d*t%T);
    }
    if(x>1){ ll128 t=((ll128)1*B)%T; t=(t+1)%T; d=(ull)((ll128)d*t%T); }
    ll128 prod=(ll128)(B%T)*(d%T)%T;
    ull ans=(ull)(prod/2);
    printf("%llu\n",ans%M);
    return 0;
}
