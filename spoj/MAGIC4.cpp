#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MOD=1000000007,N=100000;
int n,mu[N+1],prime[N+1],cnt;
bool notp[N+1];
ll T[N+1],ans=1;
inline ll qpow(ll a,ll b,ll mod){
    ll r=1;
    for(a%=mod;b;b>>=1,a=a*a%mod)
        if(b&1)r=r*a%mod;
    return r;
}
int main(){
    ios::sync_with_stdio(false);
    if(!(cin>>n)||n<=0||n>100000){cout<<"ERROR\n";return 0;}
    mu[1]=1;T[0]=0;
    for(int i=1;i<=n;i++)T[i]=1LL*i*(i+1)/2;
    for(int i=2;i<=n;i++){
        if(!notp[i])prime[++cnt]=i,mu[i]=-1;
        for(int j=1;j<=cnt&&i*prime[j]<=n;j++){
            notp[i*prime[j]]=1;
            if(i%prime[j]==0){mu[i*prime[j]]=0;break;}
            else mu[i*prime[j]]=-mu[i];
        }
    }
    vector<ll>E(n+1,0);
    for(int d=1;d<=n;d++)
        if(mu[d])
            for(int i=d;i<=n;i+=d)
                E[i]+=1LL*mu[d]*d*T[n/d];
    for(int i=1;i<=n;i++){
        ll exp=E[i]%(MOD-1);
        ans=ans*qpow(i,exp,MOD)%MOD;
    }
    cout<<ans<<"\n";
}
