#include <bits/stdc++.h>
typedef long long ll;const ll MOD=1000000007LL;
int main(){ll N;if(scanf("%lld",&N)!=1)return 0;
ll n=N%MOD;ll s=n*((N+1)%MOD)%MOD*500000004LL%MOD;
printf("%lld\n",s*s%MOD);return 0;}
