#include <bits/stdc++.h>
using namespace std;
const long long P=998244353;
long long pw(long long b,long long e,long long m){ long long r=1%m; b%=m; while(e>0){ if(e&1) r=r*b%m; b=b*b%m; e>>=1; } return r; }
int main(){
    long long N,K,M; scanf("%lld %lld %lld",&N,&K,&M);
    long long mm=M%P;
    if(mm==0){ printf("0\n"); return 0; }
    long long e=pw(K% (P-1), N, P-1);   /* K^N mod (P-1) */
    printf("%lld\n", pw(mm,e,P));
    return 0;
}
