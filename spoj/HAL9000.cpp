#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll P=1000000007;
ll pw(ll a,ll e){ll r=1;for(a%=P;e;e>>=1,a=a*a%P)if(e&1)r=r*a%P;return r;}
int main(){int T;scanf("%d",&T);while(T--){int d;ll n;scanf("%d%lld",&d,&n);static ll a[1005],b[1005],w[1005];for(int i=0;i<d;i++)scanf("%lld",a+i);for(int i=0;i<d;i++)scanf("%lld",b+i);for(int i=0;i<d;i++)scanf("%lld",w+i);ll S=0;for(int i=0;i<d;i++)S+=b[i];ll ans=0;if(S==1){ll tot=0;for(int i=0;i<d;i++)tot=(tot+a[i])%P;ll c=n+1;ans=(c/d%P)*tot%P;for(int i=0;i<c%d;i++)ans=(ans+a[i])%P;}else{ll inv=pw((S-1)%P,P-2),pre=0;for(int i=0;i<d;i++){pre=(pre+b[i])%P;ll v=(pre*inv%P-1+P)%P;ans=(ans+v*((w[i]-a[i]+P)%P))%P;}ans=(ans+w[0])%P;}printf("%lld\n",ans);}}
