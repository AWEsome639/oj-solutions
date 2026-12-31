#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll best(ll H,ll W){
    ll res=LLONG_MAX;
    for(ll a=1;a<H;a++){
        ll s1=a*W, rem=(H-a)*W;
        ll h2=H-a;
        vector<ll> c;
        c.push_back(s1);
        // split remaining block horizontally
        ll b=h2/2;
        c.push_back(b*W); c.push_back((h2-b)*W);
        sort(c.begin(),c.end()); res=min(res,c[2]-c[0]);
        // split remaining block vertically
        c.clear(); c.push_back(s1);
        ll w2=W/2;
        c.push_back((h2)*w2); c.push_back((h2)*(W-w2));
        sort(c.begin(),c.end()); res=min(res,c[2]-c[0]);
    }
    return res;
}
int main(){
    ll H,W; if(scanf("%lld %lld",&H,&W)!=2) return 1;
    ll ans=min(best(H,W),best(W,H));
    printf("%lld\n",ans);
    return 0;
}
