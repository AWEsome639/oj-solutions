#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int T; scanf("%d",&T);
    while(T--){
        int n; scanf("%d",&n);
        vector<ll> a(n);
        ll sum=0;
        for(int i=0;i<n;i++){ scanf("%lld",&a[i]); sum+=a[i]; }
        vector<ll> od, ev;
        for(auto v:a) ((v&1)?od:ev).push_back(v);
        sort(od.rbegin(), od.rend()); sort(ev.rbegin(), ev.rend());
        long long o=od.size(), e=ev.size();
        long long best=-1;
        if(o>=2){
            long long k = min(e, o-1);
            long long S = od[0]+od[1]+2*k;
            best=max(best,S);
        }
        if(e>=2){
            long long k = min(o, e-1);
            long long S = ev[0]+ev[1]+2*k;
            best=max(best,S);
        }
        if(o>=1 && e>=1){
            long long k = min(o,e);
            long long P = (k>=1)? 2*k-1 : 0;
            long long S = od[0]+ev[0]+P;
            best=max(best,S);
        }
        long long total = (2*sum - best)/2;
        printf("%lld\n", total);
    }
    return 0;
}
