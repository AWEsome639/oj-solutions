#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
const ll MOD=1000000007LL;
const int MAXN=10000000;
static char comp[MAXN+1];
vector<int> primes;
void sieve(int n){
    for(int i=2;i<=n;i++){
        if(!comp[i]){ primes.push_back(i); if((ll)i*i<=n) for(int j=i*i;j<=n;j+=i) comp[j]=1; }
    }
}
ll pw(ll b,ll e){ ll r=1; b%=MOD; while(e>0){ if(e&1) r=r*b%MOD; b=b*b%MOD; e>>=1;} return r; }
int main(){
    int n;
    bool init=false;
    vector<int> qs;
    while(scanf("%d",&n)==1 && n>0) qs.push_back(n);
    int mx=0; for(int q: qs) if(q>mx) mx=q;
    sieve(mx);
    for(int q: qs){
        ll ans=1;
        for(int p: primes){
            if(p>q) break;
            ll e=0, t=q;
            while(t){ t/=p; e+=t; }
            e -= (e&1);
            if(e) ans=ans*pw(p,e)%MOD;
        }
        printf("%lld\n",ans);
    }
    return 0;
}
