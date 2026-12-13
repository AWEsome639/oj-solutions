#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=1000000007;
int main(){
    int n; scanf("%d",&n);
    vector<ll> A(n),B(n),C(n);
    for(int i=0;i<n;i++){
        ll l,j,k; scanf("%lld %lld %lld",&l,&j,&k);
        A[i]=l-j; B[i]=j-k; C[i]=k-l;
    }
    auto sumAbs=[&](vector<ll>& v){
        sort(v.begin(),v.end());
        ll s=0, pref=0;
        for(int i=0;i<n;i++){
            ll vi=((v[i]%MOD)+MOD)%MOD;
            s=(s + vi*i - pref)%MOD;
            pref=(pref+vi)%MOD;
        }
        return (s%MOD+MOD)%MOD;
    };
    ll ans=(sumAbs(A)+sumAbs(B)+sumAbs(C))%MOD;
    ll inv2=(MOD+1)/2;
    ans=ans*inv2%MOD;
    printf("%lld\n",ans);
    return 0;
}
// Time: O(n log n), Memory: O(n)
