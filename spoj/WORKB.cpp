#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    for(int tc=1;tc<=T;tc++){
        int n; ll a,b;
        scanf("%d %lld %lld",&n,&a,&b);
        ll first; scanf("%lld",&first);
        ll ans=2*a + (ll)n*b;
        ll prev=first;
        for(int i=1;i<n;i++){
            ll t; scanf("%lld",&t);
            ll d=t-prev;
            ll stay=b*(d-1);
            ans += min(2*a, stay);
            prev=t;
        }
        printf("Case #%d: %lld\n",tc,ans);
    }
    return 0;
}
