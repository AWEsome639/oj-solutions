#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 998244353;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    int T = N*N;
    vector<ll> fact(T+1), inv(T+1);
    fact[0]=1;
    for(int i=1;i<=T;i++) fact[i]=fact[i-1]*i%MOD;
    inv[T]=1;
    {   ll b=fact[T], e=MOD-2, r=1; while(e){ if(e&1) r=r*b%MOD; b=b*b%MOD; e>>=1; } inv[T]=r; }
    for(int i=T;i>=1;i--) inv[i-1]=inv[i]*i%MOD;
    auto C=[&](int n,int k)->ll{
        if(k<0||k>n||n<0) return 0;
        return fact[n]*inv[k]%MOD*inv[n-k]%MOD;
    };
    ll S=0;
    ll mid = fact[N-1]*fact[N-1]%MOD*fact[(N-1)*(N-1)]%MOD;
    for(int v=N; v<=T-N+1; v++){
        ll t = C(v-1,N-1)*C(T-v,N-1)%MOD;
        S = (S + t)%MOD;
    }
    S = S*mid%MOD;
    ll ans = (fact[T] - (ll)N*N%MOD*S)%MOD;
    ans = ((ans%MOD)+MOD)%MOD;
    printf("%lld\n",ans);
    return 0;
}
