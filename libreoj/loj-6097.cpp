#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=10000007;
ll comb(int n,int k){
    if(k<0||k>n) return 0;
    ll res=1;
    for(int i=1;i<=k;i++) res=res*(n-k+i)/i;
    return res;
}
ll pw(ll a,ll e){
    ll r=1; a%=MOD;
    while(e){ if(e&1) r=r*a%MOD; a=a*a%MOD; e>>=1; }
    return r;
}
int main(){
    ll N;
    scanf("%lld",&N);
    vector<int> bit;
    ll x=N;
    while(x){ bit.push_back((int)(x&1)); x>>=1; }
    reverse(bit.begin(),bit.end());
    int L=(int)bit.size();
    vector<ll> c(L+1,0);
    int ones=0;
    for(int i=0;i<L;i++){
        if(bit[i]==1){
            int rem=L-i-1;
            for(int k=0;k<=rem;k++) c[ones+k]+=comb(rem,k);
            ones++;
        }
    }
    c[ones]++;
    c[0]--;
    ll ans=1;
    for(int k=1;k<=L;k++)
        if(c[k]>0) ans=ans*pw((ll)k,c[k])%MOD;
    printf("%lld\n",ans);
    return 0;
}
// Time: O(L^2 log N), Memory: O(L)
