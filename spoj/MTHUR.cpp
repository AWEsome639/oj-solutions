#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        int n; scanf("%d",&n);
        vector<ll> a(n),b(n);
        for(int i=0;i<n;i++) scanf("%lld",&a[i]);
        for(int i=0;i<n;i++) scanf("%lld",&b[i]);
        vector<ll> d(n);
        for(int i=0;i<n;i++) d[i]=a[i]-b[i];
        sort(d.begin(),d.end());
        vector<ll> pre(n+1,0);
        for(int i=0;i<n;i++) pre[i+1]=pre[i]+d[i];
        ll L,R;
        if(n&1){ L=R=d[n/2]; }
        else { L=d[n/2-1]; R=d[n/2]; }
        int m; scanf("%d",&m);
        vector<ll> f(m);
        for(int i=0;i<m;i++) scanf("%lld",&f[i]);
        sort(f.begin(),f.end());
        // smallest favourite inside [L,R]
        int idx=(int)(lower_bound(f.begin(),f.end(),L)-f.begin());
        if(idx<m && f[idx]<=R){ printf("%lld\n",f[idx]); continue; }
        // candidates: nearest below L (idx-1) and above R (idx)
        int c1=idx-1, c2=idx;
        auto cost=[&](ll g)->ll{
            int c=(int)(upper_bound(d.begin(),d.end(),g)-d.begin());
            return g*(ll)c - pre[c] + (pre[n]-pre[c]) - g*(ll)(n-c);
        };
        if(c1<0){ printf("%lld\n",f[c2]); continue; }
        if(c2>=m){ printf("%lld\n",f[c1]); continue; }
        ll v1=cost(f[c1]), v2=cost(f[c2]);
        if(v1<=v2) printf("%lld\n",f[c1]); else printf("%lld\n",f[c2]);
    }
    return 0;
}
