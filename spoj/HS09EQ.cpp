#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static ll isqrtll(ll x){ if(x<=0) return 0; ll r=(ll)sqrtl((long double)x); while((r+1)*(r+1)<=x) ++r; while(r*r>x) --r; return r; }

int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    vector<ll> q((size_t)T);
    ll mx=0;
    for(int i=0;i<T;i++){ scanf("%lld",&q[(size_t)i]); if(q[(size_t)i]>mx) mx=q[(size_t)i]; }

    // all sums c^3 + d^4 <= mx, one entry per (c,d) pair
    vector<ll> s;
    s.reserve(200000);
    for(ll c=0;;++c){
        ll c3=c*c*c;
        if(c3>mx) break;
        for(ll d=0;;++d){
            ll d4=d*d*d*d;
            if(c3+d4>mx) break;
            s.push_back(c3+d4);
        }
    }
    sort(s.begin(),s.end());
    size_t M=s.size();

    // block decomposition of value axis: F(x) = #{pairs with sum <= x} in O(1)-ish
    const int SH = 12;
    ll NB = (mx >> SH) + 2;
    vector<unsigned> start((size_t)NB+1, 0);
    for(ll b=0;b<=NB;b++){
        ll key=b<<SH;
        start[(size_t)b] = (unsigned)(lower_bound(s.begin(),s.end(),key)-s.begin());
    }

    string out; out.reserve((size_t)T*12);
    char buf[24];
    for(int qi=0;qi<T;qi++){
        ll n=q[(size_t)qi];
        ll tmax=isqrtll(n);
        ll ans=0;
        for(ll t=0;t<=tmax;t++){
            ll arg=n-t*t;                 // need #pairs with s <= arg
            unsigned b=(unsigned)(arg >> SH);
            unsigned lo=start[b], hi=start[b+1];
            unsigned cnt=lo;
            const ll* sp=s.data();
            for(unsigned i=lo;i<hi;i++){ if(sp[i]<=arg) ++cnt; }
            ans += cnt;
        }
        int k=snprintf(buf,sizeof(buf),"%lld\n",ans);
        out.append(buf,(size_t)k);
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
