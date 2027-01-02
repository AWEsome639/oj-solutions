#include <bits/stdc++.h>
using namespace std;
const long long MOD=998244353;
long long modexp(long long a,long long e){ long long r=1; a%=MOD; while(e){ if(e&1) r=r*a%MOD; a=a*a%MOD; e>>=1; } return r; }
int main(){
    int N,K;
    if(scanf("%d %d",&N,&K)!=2) return 0;
    const int LIM=200000;
    vector<char> pres(LIM+1,0);
    for(int i=0;i<N;i++){ int a; scanf("%d",&a); if(a<=LIM) pres[a]=1; }
    int MAXF = K + LIM + 10;
    vector<long long> fact(MAXF), inv_fact(MAXF);
    fact[0]=1;
    for(int i=1;i<MAXF;i++) fact[i]=fact[i-1]*i%MOD;
    inv_fact[MAXF-1]=modexp(fact[MAXF-1], MOD-2);
    for(int i=MAXF-2;i>=0;i--) inv_fact[i]=inv_fact[i+1]*(i+1)%MOD;
    auto comb=[&](int n,int r)->long long{
        if(r<0||r>n||n<0) return 0;
        return fact[n]*inv_fact[r]%MOD*inv_fact[n-r]%MOD;
    };
    long long ans=0;
    long long prefPres=0;
    long long m=0;
    while(true){
        long long ge = m - prefPres;         // gaps below m
        if(ge > K-1) break;
        long long n = (long long)K - ge - 1 + m;
        ans = (ans + comb((int)n, (int)m))%MOD;
        // move to m+1: add 1 to m; present count grows if value m present
        if(m<=LIM && pres[m]) prefPres++;
        m++;
        if(m > (long long)K + LIM) break;
    }
    printf("%lld\n",ans%MOD);
    return 0;
}
