#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 ll2;
int main(){
    ll X; if(scanf("%lld",&X)!=1) return 0;
    ll2 M = (ll2)4*X - 1;
    bool neg = (M < 0);
    unsigned long long n0 = (unsigned long long)(neg ? -M : M); // |M| <= 4e14+1
    // 分解 |M|
    vector<pair<unsigned long long,int>> fac;
    unsigned long long r = n0;
    for(unsigned long long d=2; d*d<=r; d++){
        if(r%d==0){ int c=0; while(r%d==0){ r/=d; c++; } fac.push_back({d,c}); }
    }
    if(r>1) fac.push_back({r,1});
    vector<unsigned long long> divs{1};
    for(auto &pr : fac){
        size_t sz = divs.size();
        unsigned long long p = pr.first;
        for(int c=1;c<=pr.second;c++){
            unsigned long long pw=1; for(int t=0;t<c;t++) pw*=p;
            for(size_t i=0;i<sz;i++) divs.push_back(divs[i]*pw);
        }
    }
    vector<ll> res;
    for(unsigned long long d : divs){
        unsigned long long e = n0 / d;
        ll v;
        if(!neg){
            // u^2 - v^2 = M = d*e,  u=(d+e)/2, v=(e-d)/2
            v = (ll)(((ll2)e - (ll2)d) / 2);
            // n = (v-1)/2
            res.push_back((v-1)/2);
        } else {
            // |v| = (d+e)/2
            ll av = (ll)(((ll2)d + (ll2)e) / 2);
            res.push_back((av-1)/2);
            res.push_back((-av-1)/2);
        }
    }
    sort(res.begin(),res.end());
    res.erase(unique(res.begin(),res.end()),res.end());
    printf("%d\n",(int)res.size());
    for(size_t i=0;i<res.size();i++) printf("%s%lld",i?" ":"",res[i]);
    printf("\n");
    return 0;
}
