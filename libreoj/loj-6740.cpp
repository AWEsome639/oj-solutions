#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll p, n;
ll powmod(ll a,ll e,ll mod){ll r=1;a%=mod;while(e){if(e&1)r=r*a%mod;a=a*a%mod;e>>=1;}return r;}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>p>>n;
    ll q=p-1;
    // factor q
    vector<ll> fac;
    ll x=q;
    for(ll i=2;i*i<=x;++i){
        if(x%i==0){fac.push_back(i);while(x%i==0)x/=i;}
    }
    if(x>1) fac.push_back(x);
    // primitive root
    ll g=2;
    while(true){
        bool ok=true;
        for(ll f:fac) if(powmod(g,q/f,p)==1){ok=false;break;}
        if(ok) break; ++g;
    }
    // divisors of q
    vector<ll> divs;
    for(ll i=1;i*i<=q;++i){
        if(q%i==0){divs.push_back(i);if(i!=q/i)divs.push_back(q/i);}
    }
    sort(divs.begin(),divs.end());
    vector<char> inH(p,0);
    map<ll,bool> good;
    for(ll d:divs){
        ll h=q/d;
        // subgroup of size h: generator g^d
        ll gen=powmod(g,d,p);
        ll cur=1;
        vector<ll> members;
        for(ll t=0;t<h;++t){members.push_back(cur);inH[cur]=1;cur=cur*gen%p;}
        bool ok=false;
        for(ll u:members){
            ll v=(1-u%p+p)%p;
            if(v!=0 && inH[v]){ok=true;break;}
        }
        good[d]=ok;
        for(ll u:members) inH[u]=0;
    }
    // mu over divisors of h
    auto mobius=[&](ll m)->int{
        ll y=m; int cnt=0;
        for(ll i=2;i*i<=y;++i){
            if(y%i==0){cnt++;y/=i;if(y%i==0)return 0;}
        }
        if(y>1) cnt++;
        return cnt%2?-1:1;
    };
    ll ans=0;
    for(ll d:divs){
        if(!good[d]) continue;
        ll h=q/d;
        ll mmax=n/d;
        if(mmax<=0) continue;
        // count m<=mmax with gcd(m,h)=1
        vector<ll> hd;
        for(ll i=1;i*i<=h;++i){
            if(h%i==0){hd.push_back(i);if(i!=h/i)hd.push_back(h/i);}
        }
        ll cnt=0;
        for(ll e:hd){
            int mu=mobius(e);
            if(mu) cnt+=mu*(mmax/e);
        }
        ans+=cnt;
    }
    cout<<ans<<"\n";
    return 0;
}
// Time: O(sigma(q) + d(q)*sqrt(h)), Memory: O(p)
