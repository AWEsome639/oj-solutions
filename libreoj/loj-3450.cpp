#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=1000000007;
int main(){
    int n; scanf("%d",&n);
    vector<ll> s(n), t(n);
    for(int i=0;i<n;i++) scanf("%lld",&s[i]);
    for(int i=0;i<n;i++) scanf("%lld",&t[i]);
    sort(s.begin(),s.end());
    sort(t.begin(),t.end());
    vector<pair<ll,int>> items;
    int i=0,j=0;
    while(i<n||j<n){
        if(j>=n || (i<n && s[i]<=t[j])){ items.push_back({s[i],0}); i++; }
        else { items.push_back({t[j],1}); j++; }
    }
    vector<array<ll,2>> f(n+1), nf(n+1);
    f[0][0]=1;
    for(auto& it:items){
        for(int k=0;k<=n;k++){ nf[k][0]=nf[k][1]=0; }
        if(it.second==0){
            for(int k=0;k<=n;k++){
                if(f[k][0]){
                    if(k+1<=n) nf[k+1][0]=(nf[k+1][0]+f[k][0])%MOD;
                    nf[k][1]=(nf[k][1]+f[k][0])%MOD;
                }
                if(f[k][1]){
                    if(k+1<=n) nf[k+1][1]=(nf[k+1][1]+f[k][1])%MOD;
                    nf[k][1]=(nf[k][1]+f[k][1])%MOD;
                }
            }
        } else {
            for(int k=0;k<=n;k++){
                if(f[k][0]){
                    if(k>0) nf[k-1][0]=(nf[k-1][0]+f[k][0]*k)%MOD;
                    nf[k][0]=(nf[k][0]+f[k][0])%MOD;
                }
                if(f[k][1]){
                    if(k>0) nf[k-1][1]=(nf[k-1][1]+f[k][1]*k)%MOD;
                }
            }
        }
        f.swap(nf);
    }
    ll ans=(f[0][0]+f[0][1])%MOD;
    printf("%lld\n",ans);
    return 0;
}
// Time: O(n^2), Memory: O(n)
