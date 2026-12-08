#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
static const ll MOD=1000000007;
static const int S=5000000;
static int8_t mu[S+1];
static int32_t pre[S+1];
static unordered_map<ll,ll> memo;
static inline ll modpow(ll b,ll e){ ll r=1; b%=MOD; while(e){ if(e&1) r=r*b%MOD; b=b*b%MOD; e>>=1;} return r; }
static ll M(ll n){
    if(n<=S) return pre[n];
    auto it=memo.find(n);
    if(it!=memo.end()) return it->second;
    ll ans=1;
    for(ll i=2,j;i<=n;i=j+1){
        ll q=n/i; j=n/q;
        ans -= (j-i+1)*M(q);
    }
    memo[n]=ans;
    return ans;
}
int main(){
    ll N,K,L,H;
    if(scanf("%lld %lld %lld %lld",&N,&K,&L,&H)!=4) return 0;
    ll l=(L+K-1)/K, r=H/K;
    if(l>r){ printf("0\n"); return 0; }
    // sieve mu up to S
    { vector<int> primes; vector<char> isComp(S+1,0); mu[1]=1;
      for(int i=2;i<=S;i++){
        if(!isComp[i]){ primes.push_back(i); mu[i]=-1; }
        for(size_t t=0;t<primes.size();t++){
            int p=primes[t]; ll v=(ll)i*p; if(v>S) break;
            isComp[v]=1;
            if(i%p==0){ mu[v]=0; break; }
            mu[v]=-mu[i];
        }
      }
      pre[0]=0; for(int i=1;i<=S;i++) pre[i]=pre[i-1]+mu[i];
    }
    memo.reserve(200000);
    ll l1=l-1, d=1, ans=0;
    while(d<=r){
        ll q1=r/d, q2=l1/d;
        ll dn = q1? r/q1 : r;
        if(q2){ ll t2=l1/q2; if(t2<dn) dn=t2; }
        if(dn>r) dn=r;
        ll cnt=q1-q2;
        if(cnt>0){
            ll dm = (M(dn)-M(d-1))%MOD;
            if(dm<0) dm+=MOD;
            if(dm) ans=(ans + dm*modpow(cnt,N))%MOD;
        }
        d=dn+1;
    }
    printf("%lld\n",ans%MOD);
    return 0;
}
