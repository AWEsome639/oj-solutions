#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static int S;
static char* mu;
static short* Smu;      // prefix sum of mu
static vector<int> primes;
static unordered_map<ll,ll> mem;

static inline ll isqrt(ll x){
    if(x<=0) return 0;
    ll r=(ll)sqrt((double)x);
    while(r*r>x) r--;
    while((r+1)*(r+1)<=x) r++;
    return r;
}

ll M(ll x){
    if(x<=0) return 0;
    if(x<=S) return Smu[x];
    auto it=mem.find(x);
    if(it!=mem.end()) return it->second;
    ll res=1;
    ll l=2;
    while(l<=x){
        ll q=x/l;
        ll r=x/q;
        res -= (r-l+1)*M(q);
        l=r+1;
    }
    mem[x]=res;
    return res;
}

// squarefree count <= k
ll SF(ll k){
    if(k<=0) return 0;
    ll res=0;
    ll i=1;
    for(; i*i*i<=k; i++){
        res += (ll)mu[i]*(k/(i*i));
    }
    ll i0=i;
    ll tmp=M(i0-1);
    for(ll j=k/(i0*i0); j>=1; j--){
        res += M(isqrt(k/j)) - tmp;
    }
    return res;
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    ll N,M; cin>>N>>M;
    ll big=max(N,M);
    S=(int)min((ll)min(N,M), (ll)pow((double)big, 3.0/7.0));
    if(S<1) S=1;
    mu=new char[S+1]; Smu=new short[S+1];
    for(int i=0;i<=S;i++) mu[i]=2;
    mu[1]=1; Smu[0]=0;
    for(int i=2;i<=S;i++){
        if(mu[i]==2){ primes.push_back(i); mu[i]=-1; }
        for(int p:primes){
            if((ll)i*p>S) break;
            if(i%p==0){ mu[i*p]=0; break; }
            mu[i*p]=-mu[i];
        }
    }
    for(int i=1;i<=S;i++) Smu[i]=Smu[i-1]+mu[i];

    ll ans=0, now=1, last=0;
    while(now<=N && now<=M){
        ll x=isqrt(N/now);
        ll y=isqrt(M/now);
        ll nxt;
        if(x==0||y==0) nxt=min(N,M);
        else nxt=min(min(N/(x*x), M/(y*y)), min(N,M));
        ll cur=SF(nxt);
        ans += (cur-last)*x*y;
        last=cur; now=nxt+1;
    }
    cout<<ans<<"\n";
    delete[] mu; delete[] Smu;
    return 0;
}
