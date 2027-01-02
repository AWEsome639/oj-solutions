#include <bits/stdc++.h>
static const long long MOD = 998244353;
long long pw(long long b,long long e){ long long r=1%MOD; b%=MOD; while(e){ if(e&1) r=r*b%MOD; b=b*b%MOD; e>>=1;} return r; }
// C(n,k) mod MOD for small k
long long combSmall(long long n, int k){
    if(k<0) return 0;
    if(n<k) return 0;
    long long num=1;
    for(int j=0;j<k;j++){ num = num * ((n-j)%MOD) % MOD; }
    long long den=1;
    for(int j=1;j<=k;j++) den = den*j%MOD;
    return num % MOD * pw(den, MOD-2) % MOD;
}
int main(){
    int N,K;
    if(scanf("%d %d",&N,&K)!=2) return 0;
    std::vector<long long> a(N+1);
    for(int i=1;i<=N;i++) scanf("%lld",&a[i]);
    long long S=0;
    for(int i=2;i<=N;i++) S += a[i];
    if(a[1] < S + (long long)K){ printf("0\n"); return 0; }
    long long ways=1;
    for(int i=2;i<=N;i++) ways = ways * combSmall(a[i] + K - 1, K-1) % MOD;
    long long extra = combSmall(a[1] - S - 1, K-1);
    printf("%lld\n", ways*extra%MOD);
    return 0;
}
