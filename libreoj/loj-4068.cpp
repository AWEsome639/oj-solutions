#include <bits/stdc++.h>
using namespace std;
const int MOD=998244353;
const int MAXN=200005;

long long fact[MAXN], invfact[MAXN];
long long pw(long long a,long long b){long long r=1;while(b){if(b&1)r=r*a%MOD;a=a*a%MOD;b>>=1;}return r;}

int main(){
    fact[0]=1;
    for(int i=1;i<MAXN;i++) fact[i]=fact[i-1]*i%MOD;
    invfact[MAXN-1]=pw(fact[MAXN-1],MOD-2);
    for(int i=MAXN-2;i>=0;i--) invfact[i]=invfact[i+1]*(i+1)%MOD;
    int T; cin>>T;
    while(T--){
        int n,m; cin>>n>>m;
        int k=n-m, s=k-m;
        if(s<0){cout<<0<<"\n";continue;}
        long long sum=0;
        for(int j=0;j<=s;j++){
            long long c=fact[s]*invfact[j]%MOD*invfact[s-j]%MOD;
            long long term=c*fact[k-j]%MOD;
            if(j&1) sum=(sum-term+MOD)%MOD;
            else sum=(sum+term)%MOD;
        }
        long long perm=fact[k]*invfact[s]%MOD;
        long long ans=perm*sum%MOD;
        cout<<ans<<"\n";
    }
    return 0;
}
// Time: O(n + sum s), Memory: O(n)
