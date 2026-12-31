#include <bits/stdc++.h>
using namespace std;
static const long long MOD=998244353;
static long long pw(long long b,long long e){long long r=1;b%=MOD;while(e>0){if(e&1)r=r*b%MOD;b=b*b%MOD;e>>=1;}return r;}
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<long long> A(N);
    for(int i=0;i<N;i++) scanf("%lld",&A[i]);
    vector<long long> inv(N+2), H(N+2,0);
    for(int i=1;i<=N;i++) inv[i]=pw(i,MOD-2);
    for(int i=1;i<=N;i++) H[i]=(H[i-1]+inv[i])%MOD;
    long long f=H[N]; long long ans=0;
    for(int i=1;i<=N;i++){
        ans=(ans + (A[i-1]%MOD)*f)%MOD;
        if(i<N){ f=(f + H[N-i] - H[i])%MOD; if(f<0) f+=MOD; }
    }
    printf("%lld\n",ans);
    return 0;
}
