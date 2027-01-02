#include <bits/stdc++.h>
#include <numeric>
using namespace std;
typedef long long ll;
vector<ll> divisors(ll x){
    vector<ll> r;
    for(ll d=1; d*d<=x; ++d) if(x%d==0){ r.push_back(d); if(d!=x/d) r.push_back(x/d); }
    sort(r.begin(), r.end());
    return r;
}
int main(){
    int n; scanf("%d",&n);
    vector<ll> a(n), b(n);
    for(int i=0;i<n;i++) scanf("%lld %lld",&a[i],&b[i]);
    ll best=0;
    for(int t=0;t<2;t++){
        ll r0 = t? b[0] : a[0];
        ll b0 = t? a[0] : b[0];
        vector<ll> dx = divisors(r0);
        for(ll x : dx){
            ll g = b0; bool bad=false;
            vector<int> freeIdx;
            for(int i=1;i<n;i++){
                bool ca = (a[i]%x==0), cb = (b[i]%x==0);
                if(ca&&cb) freeIdx.push_back(i);
                else if(ca) g = std::gcd(g, b[i]);
                else if(cb) g = std::gcd(g, a[i]);
                else { bad=true; break; }
            }
            if(bad) continue;
            // y must divide g
            for(ll y : divisors(g)){
                bool ok=true;
                for(int i : freeIdx){
                    if(a[i]%y!=0 && b[i]%y!=0){ ok=false; break; }
                }
                if(!ok) continue;
                ll gg = std::gcd(x,y);
                ll lcm = x/gg*y;
                if(lcm>best) best=lcm;
            }
        }
    }
    printf("%lld\n",best);
    return 0;
}
