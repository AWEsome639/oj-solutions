#include <bits/stdc++.h>
using namespace std;
const long long MOD=998244353;
const long long INV2=(MOD+1)/2;

long long pw(long long a,long long b){
    long long r=1; a%=MOD;
    while(b){ if(b&1) r=r*a%MOD; a=a*a%MOD; b>>=1; }
    return r;
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin>>n;
    if(n<=2){ cout<<1<<"\n"; return 0; }
    vector<long long> fact(n+1);
    fact[0]=1;
    for(int i=1;i<=n;i++) fact[i]=fact[i-1]*i%MOD;
    long long ans=n; // k=1 stars
    for(int k=2;k<=n;k++){
        long long perm=fact[n]*pw(fact[n-k],MOD-2)%MOD;
        long long b=(pw(k,n-k)-2*pw(k-1,n-k)%MOD+MOD)%MOD;
        b=(b+pw(k-2,n-k))%MOD;
        long long term=perm*INV2%MOD*b%MOD;
        ans=(ans+term)%MOD;
    }
    cout<<ans<<"\n";
    return 0;
}
// Time: O(n log n), Memory: O(n)
