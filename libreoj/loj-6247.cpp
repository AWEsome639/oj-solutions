#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
ll pw(ll a,ll b){ll r=1;a%=MOD;while(b){if(b&1)r=r*a%MOD;a=a*a%MOD;b>>=1;}return r;}
int main(){ll n;int K;if(scanf("%lld %d",&n,&K)!=2)return 0;
 ll omega=pw(3,(MOD-1)/K);
 ll sum=0;ll wj=1;
 for(int j=0;j<K;j++){
   ll base=(1+wj)%MOD;
   sum+=pw(base,n);if(sum>=MOD)sum-=MOD;
   wj=wj*omega%MOD;
 }
 ll invK=pw(K,MOD-2);
 printf("%lld\n",sum*invK%MOD);return 0;}
