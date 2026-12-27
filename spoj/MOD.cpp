#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll mod_pow(ll a, ll e, ll mod){
    ll r=1%mod; a%=mod;
    while(e>0){
        if(e&1) r=(__int128)r*a%mod;
        a=(__int128)a*a%mod;
        e>>=1;
    }
    return r;
}
static ll ex_gcd(ll a, ll b, ll &x, ll &y){
    if(b==0){ x=1; y=0; return a; }
    ll x1,y1;
    ll g=ex_gcd(b, a%b, x1, y1);
    x=y1;
    y=x1 - (a/b)*y1;
    return g;
}
static ll inv_mod(ll a, ll mod){
    ll x,y;
    ex_gcd(a, mod, x, y);
    x %= mod;
    if(x<0) x+=mod;
    return x;
}
struct CustomHash {
    static uint64_t splitmix64(uint64_t x){ x += 0x9e3779b97f4a7c15ULL; x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL; x=(x^(x>>27))*0x94d049bb133111ebULL; return x^(x>>31); }
    size_t operator()(uint64_t x) const { static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count(); return splitmix64(x + FIXED_RANDOM); }
};
static ll bsgs(ll a, ll b, ll p){
    // gcd(a,p)=1, p>=1; solve a^x = b (mod p), minimal x>=0
    if(p==1) return 0;
    b%=p; a%=p;
    if(b==1%p) return 0;
    ll m=(ll)ceil(sqrt((double)p));
    while(m*m < p) m++;
    unordered_map<ll,int,CustomHash> baby;
    baby.reserve((size_t)m*2+10);
    baby.max_load_factor(0.7f);
    ll cur=1%p;
    for(int j=0;j<m;j++){
        if(baby.find(cur)==baby.end()) baby.emplace(cur,j);
        cur=(__int128)cur*a%p;
    }
    // cur = a^m
    ll am=cur;
    ll factor=inv_mod(am, p);
    ll now=b%p;
    ll best=-1;
    for(ll i=0;i<=m;i++){
        auto it=baby.find(now);
        if(it!=baby.end()){
            ll cand=i*m + it->second;
            if(best==-1 || cand<best) best=cand;
            // since i increasing and for fixed i smallest j stored, first is minimal
            return cand;
        }
        now=(__int128)now*factor%p;
    }
    return -1;
}
static ll exbsgs(ll a, ll b, ll m){
    // solve a^x = b (mod m), minimal x>=0 or -1
    if(m==1) return 0;
    a%=m; b%=m;
    if(b==1%m) return 0;
    ll k=1%m;
    ll cnt=0;
    while(true){
        ll g=std::__gcd(a, m);
        if(g==1) break;
        if(b % g != 0) return -1;
        m /= g;
        b /= g;
        k = (ll)((__int128)k * (a/g) % m);
        cnt++;
        if(k == b) return cnt;
        if(m==1) return cnt;
    }
    // now gcd(a,m)=1; solve a^{y} = b * inv(k) (mod m)
    ll target = (ll)((__int128)(b % m) * inv_mod(k % m, m) % m);
    ll y = bsgs(a % m, target, m);
    if(y<0) return -1;
    return y + cnt;
}
int main(){
    ll x,z,k;
    while(scanf("%lld %lld %lld",&x,&z,&k)==3){
        if(x==0 && z==0 && k==0) break;
        ll ans = exbsgs(x, k % z, z);
        if(ans<0) printf("No Solution\n");
        else printf("%lld\n", ans);
    }
    return 0;
}
