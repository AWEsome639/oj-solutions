
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;const ll MOD=1000000007;
ll pw(ll a,ll e){ll r=1;while(e>0){if(e&1)r=r*a%MOD;a=a*a%MOD;e>>=1;}return r;}
int main(){ll N;if(scanf("%lld",&N)!=1)return 0;
ll r=(pw(4,(N+1)%(MOD-1)*1LL)+MOD-1)%MOD*pw(3,MOD-2)%MOD;
printf("%lld\n",r);return 0;}
