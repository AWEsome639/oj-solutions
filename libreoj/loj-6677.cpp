#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
ll pw(ll a,ll b){ll r=1;a%=MOD;while(b){if(b&1)r=r*a%MOD;a=a*a%MOD;b>>=1;}return r;}
int main(){int a,b,c;if(scanf("%d %d %d",&a,&b,&c)!=3)return 0;int mx=a+b+c+2;
 vector<int> fact(mx+1),invf(mx+1);fact[0]=1;for(int i=1;i<=mx;i++)fact[i]=(ll)fact[i-1]*i%MOD;
 invf[mx]=(int)pw(fact[mx],MOD-2);for(int i=mx;i>=1;i--)invf[i-1]=(ll)invf[i]*i%MOD;
 ll ans=1;
 for(int i=1;i<=a;i++){ll t=(ll)fact[i+b+c-1]*fact[i-1]%MOD;t=t*invf[i+c-1]%MOD;t=t*invf[i+b-1]%MOD;ans=ans*t%MOD;}
 printf("%lld\n",ans);return 0;}
