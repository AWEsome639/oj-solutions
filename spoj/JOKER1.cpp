#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    const ll MOD=1000000007LL;
    while(T--){
        int n; scanf("%d",&n);
        vector<int> a(n);
        for(int i=0;i<n;i++) scanf("%d",&a[i]);
        sort(a.begin(),a.end());
        ll ans=1;
        for(int i=0;i<n;i++){
            ll choices=(ll)a[i]-i;
            if(choices<=0){ ans=0; break; }
            ans=ans*(choices%MOD)%MOD;
        }
        printf("%lld\n",ans);
    }
    printf("KILL BATMAN\n");
    return 0;
}
