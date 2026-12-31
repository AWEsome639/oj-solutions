#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n; if(scanf("%d",&n)!=1) return 0;
        vector<ll> a(n);
        ll x=0;
        for(int i=0;i<n;i++){ if(scanf("%lld",&a[i])!=1) return 0; x^=a[i]; }
        ll cnt=0;
        if(x!=0) for(int i=0;i<n;i++) if((x^a[i])<a[i]) cnt++;
        printf("%lld\n",cnt);
    }
    return 0;
}
