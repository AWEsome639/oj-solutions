#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef unsigned __int128 u128;
const ll MOD=1000000007LL;
ll pw(ll b,ll e){ll r=1;while(e){if(e&1)r=(ll)((__int128)r*b%MOD);b=(ll)((__int128)b*b%MOD);e>>=1;}return r;}
int main(){char s[100005];while(scanf("%s",s)==1){if(strcmp(s,"0")==0)break;u128 n=0;for(char*c=s;*c;c++)n=n*10+(unsigned)(*c-'0');ll nm=(ll)(n%MOD);ll n1=(ll)((n+MOD-1)%MOD);ll e=(ll)((n-2)%(MOD-1));ll ans=(ll)((__int128)nm*n1%MOD)*pw(2,e)%MOD;printf("%lld\n",ans);}return 0;}
