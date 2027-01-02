#include <cstdio>
#include <vector>
#include <algorithm>
typedef long long ll;
const ll MOD = 1000000007LL;
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    std::vector<ll> T(N), A(N);
    for(int i=0;i<N;i++) scanf("%lld",&T[i]);
    for(int i=0;i<N;i++) scanf("%lld",&A[i]);
    ll ans = 1; bool bad = false;
    for(int i=0;i<N;i++){
        bool fT = (i==0) || (T[i]!=T[i-1]);
        bool fA = (i==N-1) || (A[i]!=A[i+1]);
        ll hi = std::min(T[i], A[i]);
        ll val = -1;
        if(fT) val = T[i];
        if(fA){ if(val!=-1 && val!=A[i]){ bad=true; break; } val = A[i]; }
        if(val!=-1){ if(val > hi){ bad=true; break; } }
        else { ans = ans * (hi % MOD) % MOD; }
    }
    if(T[N-1] != A[0]) bad = true;
    if(bad) ans = 0;
    printf("%lld\n", ans % MOD);
    return 0;
}
