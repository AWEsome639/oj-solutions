#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
ll pw(ll a,ll e){ ll r=1; a%=MOD; while(e){ if(e&1) r=r*a%MOD; a=a*a%MOD; e>>=1;} return r; }
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<int> A(N+1,0);
    for(int i=1;i<N;i++) scanf("%d",&A[i]);
    vector<ll> E(N+2,0), ss(N+3,0);
    for(int i=N-1;i>=1;i--){
        ll s=(ss[i+1]-ss[i+A[i]+1])%MOD; if(s<0) s+=MOD;
        ll inv=pw(A[i],MOD-2);
        E[i]=((A[i]+1)%MOD + s)%MOD*inv%MOD;
        ss[i]=(E[i]+ss[i+1])%MOD;
    }
    printf("%lld\n",E[1]%MOD);
    return 0;
}
