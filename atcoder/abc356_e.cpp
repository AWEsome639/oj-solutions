#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    const int MX = 1000000;
    vector<int> cnt(MX+2,0);
    vector<int> a(N);
    int mx=0;
    for(int i=0;i<N;i++){ scanf("%d",&a[i]); cnt[a[i]]++; mx=max(mx,a[i]); }
    vector<ll> pre(MX+2,0);
    for(int v=1;v<=MX+1;v++) pre[v]=pre[v-1]+cnt[v];
    ll ans=0;
    for(int v=1; v<=mx; v++){
        ll c=cnt[v]; if(!c) continue;
        ans += c*(c-1)/2;          // equal pairs: floor=1
        for(ll k=1; k*v<=mx; k++){
            ll lo = (k==1? (ll)v+1 : k*v), hi=min((ll)mx, (k+1)*v-1);
            if(lo>hi) continue;
            ll cc = pre[hi]-pre[lo-1];
            ans += k*c*cc;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
