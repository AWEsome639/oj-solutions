#include <bits/stdc++.h>
using namespace std;
int main(){
    long long N,M,P; if(scanf("%lld %lld %lld",&N,&M,&P)!=3) return 0;
    long long r=1%M, b=N%M;
    while(P>0){ if(P&1) r=r*b%M; b=b*b%M; P>>=1; }
    printf("%lld\n", r%M);
    return 0;
}
